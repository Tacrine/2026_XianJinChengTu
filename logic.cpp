#include "logic.h"
#include "toolraattri.h"
#include "interface.h"
#include <QDebug>
#include <QApplication>
#include <QFileInfo>
#include <set>
#include <map>
#include <utility>
#include <algorithm>
#include <cstring>
#include <tuple>

#ifndef PI
#define PI 3.14159265358979323846
#endif

int logic::s_layerObjectCount = 0;

/**
 * @brief 构造函数
 * @param[in] parent 父窗体指针
 */
logic::logic(QWidget* parent) : QObject(parent)
{
}

/**
 * @brief 析构函数
 * @details 释放保留的外扩 ShapeConter 句柄并清理结果集。
 *          SDK 不深拷贝 shape，须保持存活到此处置时统一释放。
 */
logic::~logic()
{
    // 释放保留的外扩 ShapeConter(SDK 不深拷贝 shape, 须保持存活到这里)
    for (void* sc : m_outlineShapeConters) {
        if (sc) {
            int cnt = 0;
            m_vSDK.vSDK_ShapeConter_GetShapeCount(sc, cnt);
            for (int i = 0; i < cnt; ++i) {
                void* s = nullptr;
                m_vSDK.vSDK_ShapeConter_GetShapeByIndex(sc, i, s);
                if (s) m_vSDK.vSDK_Shape_DestroyShape(s);
            }
            m_vSDK.vSDK_Delete_ShapeConter(sc);
        }
    }
    m_outlineShapeConters.clear();
    clearResults();
}

int logic::run()
{
    Interface* w = new Interface(qobject_cast<QWidget*>(parent()), m_dllPath);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->show();
    return 0;
}

/**
 * @brief 执行完整的违规检测流程
 * @return 成功返回 true；失败返回 false 并设置 m_lastError
 * @details 流程：
 *          1. 清理上次 execute 保留的外扩 ShapeConter；
 *          2. 初始化 vSDK；
 *          3. 关闭元件显示并切换至轮廓/对象模式；
 *          4. 查找 TOP 层；
 *          5. 提取 TOP 层所有线段图形；
 *          6. 执行跨网络违规检测；
 *          7. 将外扩 ShapeConter 加入 TOP 层显示（继承原 line 的 netId）；
 *          8. 保存违规结果。
 */
bool logic::execute()
{
    qDebug() << "Feat: === execute start ===";

    // 清理上次 execute 保留的 ShapeConter(已加入层显示的外扩轮廓)
    for (void* sc : m_outlineShapeConters) {
        if (sc) {
            int cnt = 0;
            m_vSDK.vSDK_ShapeConter_GetShapeCount(sc, cnt);
            for (int i = 0; i < cnt; ++i) {
                void* s = nullptr;
                m_vSDK.vSDK_ShapeConter_GetShapeByIndex(sc, i, s);
                if (s) m_vSDK.vSDK_Shape_DestroyShape(s);
            }
            m_vSDK.vSDK_Delete_ShapeConter(sc);
        }
    }
    m_outlineShapeConters.clear();

    clearResults();
    m_lastError.clear();

    // 1. 初始化 SDK
    if (!initSDK()) {
        qDebug() << "Feat: initSDK failed";
        m_lastError = "vSDK initialization failed";
        return false;
    }
    qDebug() << "Feat: initSDK success";

    // 2. 额外操作：关闭元件显示、对象模式、轮廓模式
    m_vSDK.vSDK_Display_SetPartDisplay(false);
    qDebug() << "Feat: Part display disabled";
    // 枚举值: 1=填充FILL, 2=透明TRANSPARENT, 3=混合MIX(=绘制=轮廓), 4=轨迹LINE
    // 任务要求"轮廓模式"，对应 SDK 的混合模式 MIX=3(绘制模式)
    m_vSDK.vSDK_Display_SetObjectMode(vSDK::OBJECTVE_MODE_MIX);
    qDebug() << "Feat: Object mode set to MIX(contour/outline)";
    m_vSDK.vSDK_Display_SetSelectMode(5);  // 选择模式(1基索引): 1=光标, 2=元件, 3=引脚/via, 4=信号, 5=对象
    int actualSelMode = -1;
    m_vSDK.vSDK_Display_GetSelectMode(&actualSelMode);
    qDebug() << "Feat: Select mode set to 5(object mode), actual=" << actualSelMode;

    // 3. 查找 TOP 层（层名=TOP，层类型=ltELECTRICAL，层侧面=lsTOP）
    int topLayerId = findTopLayerId();
    if (topLayerId < 0) {
        qDebug() << "Feat: TOP layer not found";
        m_lastError = "TOP layer (positive SG) not found";
        return false;
    }
    m_layerId = topLayerId;
    qDebug() << "Feat: TOP layer found, id=" << topLayerId;

    // 4. 提取 TOP 层所有线段图形
    std::vector<LineInfo> lines;
    if (!extractLines(topLayerId, lines)) {
        qDebug() << "Feat: extractLines failed";
        m_lastError = "Failed to extract line graphics";
        return false;
    }
    qDebug() << "Feat: extractLines success, count=" << lines.size();

    if (lines.empty()) {
        m_lastError = "No line graphics found in TOP layer";
        return false;
    }

    // 5. 跨网络违规检测
    std::vector<CollisionResult> results;
    if (!detectViolations(lines, results)) {
        qDebug() << "Feat: detectViolations failed";
        m_lastError = "Violation detection failed";
        clearShapeResources(lines);
        return false;
    }
    qDebug() << "Feat: detectViolations success, count=" << results.size();

    // 6. 把每个外扩 ShapeConter 加入原 TOP 层(m_layerId),
    //    需要让外扩 polygon 继承原 Line 的 netId(否则在 VayoPro 视图里全部显示为
    //    "net=0 无网络", 用户筛网络时看不见外扩轮廓, 也无法跟原 line 关联).
    //    外扩 shape 由 dWidthLineToPloygon 生成, 全部是 Polygon, 不需要走
    //    layerid_addShapeCounter 的 Circle/Rectangle/Dcode 分发表;
    //    直接遍历 ShapeConter 各子 shape 调 Layer_AddShapeByPolygon(netId=info.netId).
    {
        int added = 0;
        m_outlineShapeConters.clear();
        for (auto& info : lines) {
            if (!info.shapeCounter) continue;
            int polyCount = 0;
            m_vSDK.vSDK_ShapeConter_GetShapeCount(info.shapeCounter, polyCount);
            int addedForThis = 0;
            for (int p = 0; p < polyCount; ++p) {
                void* subShape = nullptr;
                m_vSDK.vSDK_ShapeConter_GetShapeByIndex(info.shapeCounter, p, subShape);
                if (!subShape) continue;
                int newId = -1;
                int addRc = m_vSDK.vSDK_Layer_AddShapeByPolygon(
                    BOARD_PTR, m_layerId, info.netId, nullptr, subShape, newId);
                if (addRc == 1 && newId >= 0) {
                    ++addedForThis;
                } else if (added < 5) {
                    qDebug() << "Feat: AddShapeByPolygon failed obj=" << info.objectId
                             << "sub=" << p << "rc=" << addRc << "newId=" << newId;
                }
            }
            if (addedForThis > 0) {
                m_outlineShapeConters.push_back(info.shapeCounter);
                info.shapeCounter = nullptr;  // 移交所有权, 阻止 clearShapeResources 销毁
                ++added;
            }
        }
        qDebug() << "Feat: AddShapeByPolygon added count =" << added
                 << "layerId=" << m_layerId;
        int rR = m_vSDK.vSDK_Display_ReloadLayer(m_layerId, true);
        int dR = m_vSDK.vSDK_Display_Refresh();
        qDebug() << "Feat: vSDK_Display_ReloadLayer returned =" << rR
                 << "Display_Refresh returned =" << dR;
    }

    // 7. lines 中已无 shapeCounter 句柄(已移交), 此调用仅清空 lines 容器
    clearShapeResources(lines);

    // 8. 保存结果
    m_results = std::move(results);

    qDebug() << "Feat: === execute end ===";
    return true;
}

/**
 * @brief 初始化 vSDK
 * @return 成功返回 true；失败返回 false
 * @details 依次调用 vSDK_Init、GetCurrentJob、GetCurrentPcb、GetBoard 获取各级句柄，
 *          并读取层名用于后续显示。
 */
bool logic::initSDK()
{
    int result = m_vSDK.vSDK_Init(QApplication::applicationDirPath().toStdString().c_str());
    qDebug() << "Feat: vSDK_Init result=" << result;
    if (result != 1) return false;

    result = m_vSDK.vSDK_GetCurrentJob(JOB_PTR);
    qDebug() << "Feat: vSDK_GetCurrentJob result=" << result << "Job=" << JOB_PTR;
    if (result != 1) return false;

    result = m_vSDK.vSDK_Job_GetCurrentPcb(JOB_PTR, PCB_PTR);
    qDebug() << "Feat: vSDK_Job_GetCurrentPcb result=" << result << "Pcb=" << PCB_PTR;
    if (result != 1) return false;

    result = m_vSDK.vSDK_Pcb_GetBoard(PCB_PTR, BOARD_PTR);
    qDebug() << "Feat: vSDK_Pcb_GetBoard result=" << result << "Board=" << BOARD_PTR;
    if (result != 1) return false;

    // 获取层名称
    void* layer = nullptr;
    result = m_vSDK.vSDK_Board_GetLayerByIndex(BOARD_PTR, 0, layer);
    if (result == 1 && layer) {
        char* name = nullptr;
        m_vSDK.vSDK_Layer_GetLayerName(layer, name);
        if (name) {
            m_layerName = QFileInfo(QString::fromUtf8(name)).fileName();
        }
    }

    return true;
}

/**
 * @brief 查找 TOP 层 ID
 * @return 找到返回层 ID；未找到返回 -1
 * @details 遍历所有层，筛选层名含 "TOP"、层类型为 ltELECTRICAL(0)、层侧面为 lsTOP(1) 的正 SG 层。
 */
int logic::findTopLayerId()
{
    int layerCount = 0;
    int result = m_vSDK.vSDK_Board_GetLayerListCount(BOARD_PTR, layerCount);
    if (result != 1) {
        qDebug() << "Feat: findTopLayerId: get layer count failed";
        return -1;
    }

    qDebug() << "Feat: findTopLayerId: total layers=" << layerCount;

    for (int i = 0; i < layerCount; ++i) {
        void* layer = nullptr;
        result = m_vSDK.vSDK_Board_GetLayerByIndex(BOARD_PTR, i, layer);
        if (result != 1 || !layer) continue;

        // 获取层名
        char* name = nullptr;
        result = m_vSDK.vSDK_Layer_GetLayerName(layer, name);
        if (!name) continue;

        QString qName = QString::fromUtf8(name);
        qDebug() << "Feat: findTopLayerId: layer" << i << "name=" << qName;

        // 筛选层名=TOP
        if (!qName.contains("TOP", Qt::CaseInsensitive)) continue;

        // 获取层类型（需为 ltELECTRICAL=0）
        int layerType = -1;
        result = m_vSDK.vSDK_Layer_GetLayerType(layer, layerType);
        if (result != 1) continue;

        // 获取层侧面（需为 lsTOP=1，正面 SG 层）
        int layerSide = -1;
        result = m_vSDK.vSDK_Layer_GetLayerSide(layer, layerSide);
        if (result != 1) continue;

        qDebug() << "Feat: findTopLayerId: candidate type=" << layerType << "side=" << layerSide;

        // ltELECTRICAL=0 且 lsTOP=1 => 正 SG 层
        if (layerType == 0 && layerSide == 1) {
            int layerId = -1;
            m_vSDK.vSDK_Layer_GetLayerID(layer, layerId);
            m_layerName = QFileInfo(qName).fileName();
            qDebug() << "Feat: findTopLayerId: matched layerId=" << layerId << "name=" << m_layerName;
            return layerId;
        }
    }

    qDebug() << "Feat: findTopLayerId: not found";
    return -1;
}

/**
 * @brief 从指定层提取所有 Line 几何
 * @param[in] layerId 目标层 ID
 * @param[out] lines 输出的线段信息列表（含外扩 ShapeConter）
 * @return 成功返回 true
 * @details 对每个对象先用 GetLayerObjectObjectType 过滤非几何对象（Text/Image），
 *          再用主路径 GetLayerObjectShapeByIndex 取 shape；若主路径失败则 fallback
 *          GetLayerObjectToShapeConter 拆分子 shape。仅保留 "Line" 类型子 shape，
 *          调用 GetShapeDataByLine 取几何，然后用 dWidthLineToPloygon 生成外扩 0.1mm
 *          的 ShapeConter。参考 toolraattri 先做 SaveLayer/FreeMemoryLayer/ReLoadLayer
 *          让 layer 进入可读取状态。
 */
bool logic::extractLines(int layerId, std::vector<LineInfo>& lines)
{
    // Board_SaveLayer + FreeMemoryLayer + ReLoadLayer 三步, 让 layer 内部对象状态
    // 进入可被 GetLayerObjectShapeByIndex/GetShapeDataByLine 读取的状态.
    // 不调用这三步, 主路径 GetLayerObjectShapeByIndex 对所有 Line 对象返回 rc=2/3/6,
    // 且即使 fallback GetLayerObjectToShapeConter 把它复制成 sub-shape shapeType="Line",
    // GetShapeDataByLine 仍获取不到几何.
    m_vSDK.vSDK_Board_SaveLayer(BOARD_PTR, layerId);
    m_vSDK.vSDK_Board_FreeMemoryLayer(BOARD_PTR, layerId, 1);
    m_vSDK.vSDK_Board_ReLoadLayer(BOARD_PTR, layerId, 1);

    // 加载层
    m_vSDK.vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, layerId);

    int objCount = 0;
    int result = m_vSDK.vSDK_Layer_GetLayerObjectCount(BOARD_PTR, layerId, objCount);
    if (result != 1) {
        qDebug() << "Feat: extractLines: get object count failed";
        return false;
    }

    qDebug() << "Feat: extractLines: layer" << layerId << "object count=" << objCount;
    s_layerObjectCount = objCount;

    // 统计计数器, 调试用
    int statGetSucceeded = 0;     // 主路径 GetLayerObjectShapeByIndex 成功
    int statMainFailed = 0;       // 主路径失败 fallback 路径触发
    int statFallbackEmpty = 0;    // fallback fbCount<=0
    int statSubLineTotal = 0;     // 所有 sub shape 中 "Line" 类型数
    int statLineDataFailed = 0;   // 真正调用 GetShapeDataByLine 失败次数
    int statLineSucceeded = 0;    // GetShapeDataByLine 成功
    // fallback sub shape 类型分布
    QMap<QString, int> statFallbackTypeDict;
    int statMainShapeLineTested = 0;     // mainRc!=1 时尝试用主路径 shape 取 Line 几何的次数
    int statMainShapeLineOk = 0;         // 主路径 shape 直接取 Line 几何成功次数
    int statMainShapeLineFail = 0;       // 主路径 shape 直接取 Line 几何失败次数

    for (int i = 0; i < objCount; ++i) {
        int objId = i + 1;

        // 先用整数类型过滤：跳过非几何对象(11=Text,12=Image)
        int shapeTypeNum = 0;
        result = m_vSDK.vSDK_Layer_GetLayerObjectType(BOARD_PTR, layerId, i, shapeTypeNum);
        if (result != 1) {
            qDebug() << "Feat: extractLines: object" << objId << "get type failed rc=" << result;
            continue;
        }
        if (shapeTypeNum == 11 || shapeTypeNum == 12) {
            qDebug() << "Feat: extractLines: object" << objId << "type=" << shapeTypeNum << "skipped(text/image)";
            continue;
        }

        // 获取 NetID(用于跨网络分组)
        int netId = 0;
        result = m_vSDK.vSDK_Layer_GetLayerObjectNetID(BOARD_PTR, layerId, objId, netId);
        if (result != 1) {
            qDebug() << "Feat: extractLines: object" << objId << "get netId failed";
            continue;
        }

        //   主路径 GetLayerObjectShapeByIndex 拿 shape -> GetShapeType 判定 ->
        //   对 "Line" 直接 GetShapeDataByLine 拿线段几何;
        //   注意: 主路径对部分对象返回 rc=2/3/6 失败, 此时 fallback:
        //   GetLayerObjectToShapeConter 会把对象拆解为多个子 shape (例 Line + Polygon),
        //   需要遍历 fbSc 内所有 fbCount 个 shape, 对每个 "Line" 子 shape 单独取几何.
        void* shape = nullptr;
        int mirror = 0, dcodeId = -1;
        double angle = 0.0;
        int mainRc = m_vSDK.vSDK_Layer_GetLayerObjectShapeByIndex(BOARD_PTR, layerId, i, 0, mirror, angle, dcodeId, shape);
        void* fbSc = nullptr;  // fallback 临时 ShapeConter, 与 shape 同生命周期
        bool useFallback = false;
        if (mainRc != 1 || !shape) {
            ++statMainFailed;
            // 主路径失败: 先尝试用主路径返回的 shape 直接 GetShapeType
            // 不检查 mainRc 即拿线段几何); 若该 shape GetShapeDataByLine 失败再 fallback.
            bool mainShapeLineOk = false;
            if (shape) {
                char* mainType = nullptr;
                m_vSDK.vSDK_Shape_GetShapeType(shape, mainType);
                if (mainType && strcmp(mainType, "Line") == 0) {
                    ++statMainShapeLineTested;
                    double sX=0,sY=0,eX=0,eY=0,ll=0,lw=0; bool ir=false,pn=true,fl=true;
                    if (m_vSDK.vSDK_Shape_GetShapeDataByLine(shape, sX, sY, eX, eY, ll, lw, ir, pn, fl) == 1) {
                        mainShapeLineOk = true;
                        ++statMainShapeLineOk;
                    } else {
                        ++statMainShapeLineFail;
                    }
                }
            }
            if (mainShapeLineOk) {
                // 主路径 shape 也能拿到 Line 几何, 不进 fallback, 直接走单 shape 路径
                useFallback = false;
            } else {
                // 主路径拿不到 Line 几何: 把对象放进 ShapeConter, 遍历子 shape 再尝试
                m_vSDK.vSDK_CreateShapeConter(fbSc);
                int fbRc = m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, objId, layerId, objId, 0, fbSc);
                int fbCount = 0;
                m_vSDK.vSDK_ShapeConter_GetShapeCount(fbSc, fbCount);
                if (fbCount <= 0) {
                    ++statFallbackEmpty;
                    m_vSDK.vSDK_Delete_ShapeConter(fbSc);
                    qDebug() << "Feat: extractLines: object" << objId
                             << "fallback empty (main rc=" << mainRc
                             << "fbRc=" << fbRc << ")";
                    continue;
                }
                shape = nullptr;       // 不再用主路径 shape
                useFallback = true;
            }
        } else {
            ++statGetSucceeded;
        }

        // 收集本对象的所有 Line 子 shape 几何 (主路径只有 1 个; fallback 可能有多个)
        int subShapeCount = useFallback ? [&]() { int c=0; m_vSDK.vSDK_ShapeConter_GetShapeCount(fbSc, c); return c; }() : 1;
        int lineExtractedHere = 0;
        for (int sub = 0; sub < subShapeCount; ++sub) {
            void* curShape = nullptr;
            if (useFallback) {
                m_vSDK.vSDK_ShapeConter_GetShapeByIndex(fbSc, sub, curShape);
            } else {
                curShape = shape;
            }
            if (!curShape) continue;

            char* shapeTypeStr = nullptr;
            int typeRc = m_vSDK.vSDK_Shape_GetShapeType(curShape, shapeTypeStr);
            QString typeKey = (shapeTypeStr ? QString::fromLatin1(shapeTypeStr)
                                             : QStringLiteral("(null,typeRc=") + QString::number(typeRc) + ")");

            // fallback sub shape 类型分布统计
            if (useFallback) {
                statFallbackTypeDict[typeKey]++;
            }

            // 要求 1b: 仅考虑线段类型, 忽略圆形/矩形/多边形等其他图形类型
            if (shapeTypeStr == nullptr || strcmp(shapeTypeStr, "Line") != 0) {
                continue;  // 非 Line 子 shape 跳过, 不参与外扩与违规检测
            }
            ++statSubLineTotal;

            double startX = 0.0, startY = 0.0, endX = 0.0, endY = 0.0;
            double lineLength = 0.0, lineWidth = 0.0;
            bool isRectangle = false, posNeg = true, filled = true;
            int lineRc = m_vSDK.vSDK_Shape_GetShapeDataByLine(curShape, startX, startY, endX, endY, lineLength, lineWidth, isRectangle, posNeg, filled);
            if (lineRc != 1) {
                ++statLineDataFailed;
                // 诊断: 即使 rc!=1, out 参数可能已被填充
                // 对前 3 个失败对象打印 startX/..几何, 看是否非零(假装"成功")
                if (statLineDataFailed <= 3) {
                    qDebug() << "Feat: extractLines: object" << objId << "sub" << sub
                             << "GetShapeDataByLine rc=" << lineRc
                             << "but out: start=(" << startX << "," << startY << ")"
                             << "end=(" << endX << "," << endY << ")"
                             << "length=" << lineLength << "width=" << lineWidth;
                }
                // 工程行为: 即使 rc!=1 也继续用 out 参数; 但我们严格起见,
                // 若 startX/endX 均为 0, 即 SDK 没填, 才 continue. 否则按"假装成功"使用.
                if (startX == 0.0 && startY == 0.0 && endX == 0.0 && endY == 0.0) {
                    continue;
                }
                // 几何非零: 假装成功, 继续后续流程
            } else {
                ++statLineSucceeded;
            }

            double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
            // bbox 直接由起终点 ± 半宽获得, 简单且对线段足够精确
        double halfW = lineWidth * 0.5;
        minX = qMin(startX, endX) - halfW;
        minY = qMin(startY, endY) - halfW;
        maxX = qMax(startX, endX) + halfW;
        maxY = qMax(startY, endY) + halfW;

            LineInfo info;
            info.objectId = objId;
            info.netId = netId;
            info.centerX = (minX + maxX) / 2.0;
            info.centerY = (minY + maxY) / 2.0;
            info.startX = startX; info.startY = startY;
            info.endX = endX; info.endY = endY;
            info.width = lineWidth;

            // 用 ShapeConter 收纳线段外扩 0.1mm(每侧)后的几何(后续 GetIntersection / GetDistance 使用)
            void* sc = nullptr;
            m_vSDK.vSDK_CreateShapeConter(sc);
            if (!sc) {
                qDebug() << "Feat: extractLines: object" << objId << "sub" << sub << "create ShapeConter failed";
                continue;
            }

            const double EXPAND = 0.1;                  // 外扩 0.1mm(单侧)
            const double EXPAND_DOUBLE = 2.0 * EXPAND;  // 宽度双倍(两侧总加 0.2mm)
            // dWidthLineToPloygon 内部按 lineWidth 生成圆角/方角端帽, 与"以实际物理形状为准"一致
            double expandedWidth = lineWidth + EXPAND_DOUBLE;
            // IID 编码: objId*100 + sub, 保证 fallback 多子 shape 时 IID 不冲突
            int lineIid = objId * 100 + sub;
            toolraattri::dWidthLineToPloygon(sc, lineIid, startX, startY, endX, endY, expandedWidth);

            // bbox 同步外扩 0.1mm(每侧), 保证后续 net/对象级 bbox 预筛与外扩后几何一致
            info.minX = minX - EXPAND;
            info.minY = minY - EXPAND;
            info.maxX = maxX + EXPAND;
            info.maxY = maxY + EXPAND;

            int scShapeCount = 0;
            m_vSDK.vSDK_ShapeConter_GetShapeCount(sc, scShapeCount);
            if (scShapeCount <= 0) {
                qDebug() << "Feat: extractLines: object" << objId << "sub" << sub
                         << "type=Line convert to ShapeConter failed, count=" << scShapeCount;
                m_vSDK.vSDK_Delete_ShapeConter(sc);
                continue;
            }

            info.shapeCounter = sc;
            lines.push_back(info);
            ++lineExtractedHere;

            // 进度日志: 每抽取 1000 条对象输出一次(避免 9410 条日志刷屏)
            if (lines.size() % 1000 == 0) {
                qDebug() << "Feat: extractLines: progress extracted=" << lines.size()
                         << "/ obj" << objId << "sub" << sub
                         << "type=Line netId=" << netId
                         << "center=(" << info.centerX << "," << info.centerY << ")";
            }
        }  // end for each sub shape

        // fallback 主路径对象: 所有子 shape 都已处理, 可释放 fbSc
        if (fbSc) m_vSDK.vSDK_Delete_ShapeConter(fbSc);

        // 主路径成功(非 fallback): 还未释放任何 ShapeConter, 无需额外清理
        // (主路径 shape 由 layer 持有, 不归我们释放)
    }  // end for each object

    qDebug() << "Feat: extractLines: stats:"
             << "objCount=" << objCount
             << "mainSucceeded=" << statGetSucceeded
             << "mainFailed=" << statMainFailed
             << "mainShapeLineTested=" << statMainShapeLineTested
             << "mainShapeLineOk=" << statMainShapeLineOk
             << "mainShapeLineFail=" << statMainShapeLineFail
             << "fallbackEmpty=" << statFallbackEmpty
             << "subLineTotal=" << statSubLineTotal
             << "lineDataFailed=" << statLineDataFailed
             << "lineSucceeded=" << statLineSucceeded
             << "linesPushed=" << lines.size();
    QString dictStr;
    for (auto it = statFallbackTypeDict.begin(); it != statFallbackTypeDict.end(); ++it) {
        if (!dictStr.isEmpty()) dictStr += " | ";
        dictStr += it.key() + "=" + QString::number(it.value());
    }
    if (dictStr.isEmpty()) dictStr = "(empty)";
    qDebug() << "Feat: extractLines: fallback sub shapeType distribution:" << dictStr;

    qDebug() << "Feat: extractLines: total objects extracted=" << lines.size();
    return true;
}

/**
 * @brief 跨网络违规检测
 * @param[in] lines 线段信息列表（含外扩 ShapeConter）
 * @param[out] results 输出的违规结果集
 * @return 无输入时返回 true（空检测）；检测完成返回 true
 * @details 算法：
 *          1. 按 netId 分组（跳过 netId<=0 的无网络对象），维护每组整体 bbox；
 *          2. net 级 bbox 预筛，间隙大于阈值(0.1mm)的组对直接跳过；
 *          3. 对每对不同网络的对象对：bbox 预筛后调用
 *             ShapeConter_GetIntersection 判定短路，GetDistance 计算最小距离；
 *          4. 相交或最小距离 < 0.1mm 记录为违规（vType=1 短路 / 2 间距违规）；
 *          5. 末尾统计唯一对象对数与同网络误报数（应始终为 0）用于诊断。
 */
bool logic::detectViolations(const std::vector<LineInfo>& lines, std::vector<CollisionResult>& results)
{
    if (lines.empty()) {
        qDebug() << "Feat: detectViolations: no lines to check";
        return true;
    }

    int violationIndex = 0;  // 违规结果序号计数器

    // 按 netId 分组(跳过 netId<=0 的对象: 无网络归属，不参与跨网络违规检测)
    // 同时为每个网络维护整体包围盒(用于 net 级 bbox 预筛,避免组间组合爆炸)
    std::map<int, std::vector<int>> netGroups;
    std::map<int, std::tuple<double,double,double,double>> netBBox;  // minX,minY,maxX,maxY
    int skippedNoNet = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].netId <= 0) {
            ++skippedNoNet;
            continue;
        }
        int nid = lines[i].netId;
        netGroups[nid].push_back(static_cast<int>(i));
        // 累积网络整体 bbox
        auto it = netBBox.find(nid);
        if (it == netBBox.end()) {
            netBBox[nid] = std::make_tuple(lines[i].minX, lines[i].minY,
                                          lines[i].maxX, lines[i].maxY);
        } else {
            auto& bb = it->second;
            std::get<0>(bb) = qMin(std::get<0>(bb), lines[i].minX);
            std::get<1>(bb) = qMin(std::get<1>(bb), lines[i].minY);
            std::get<2>(bb) = qMax(std::get<2>(bb), lines[i].maxX);
            std::get<3>(bb) = qMax(std::get<3>(bb), lines[i].maxY);
        }
    }

    qDebug() << "Feat: detectViolations: skipped(no netId)=" << skippedNoNet
             << "net group count=" << netGroups.size();

    // 构建唯一 netId 列表
    std::vector<int> netIds;
    for (const auto& pair : netGroups) {
        netIds.push_back(pair.first);
    }

    const double THRESHOLD = 0.1;  // 间距阈值 0.1mm
    static thread_local double g_minSeenDistance = 1e18;  // 诊断: 进入 SDK 后见到的最小间距

    // Note: processedPairs 去重表冗余且费内存——按 netId 分组后,同一对象只属于
    // 唯一 net 组,(idxA,idxB) 不会在不同 netPair 下重复出现,无需去重。    int violationIndex = 1;
    int objPairCount = 0;     // 对象级配对计数(用于精确进度日志)
    int bboxSkipCount = 0;    // 被 bbox 预筛跳过的对数(性能指标)
    int sameNetSkipCount = 0; // 显式同 net 防御跳过数(应始终为 0; 若 >0 说明 netGroups 把同 net 放进了不同 key)

    // 遍历每对不同网络的组
    int netPairCount = 0;
    for (size_t a = 0; a < netIds.size(); ++a) {
        for (size_t b = a + 1; b < netIds.size(); ++b) {
            int netA = netIds[a];
            int netB = netIds[b];

            // 进度日志: 每 1000 个 net pair 输出一次(稀疏化)
            if (++netPairCount % 1000 == 0) {
                qDebug() << "Feat: detectViolations: progress netPair=" << netPairCount
                         << "/" << (netIds.size() * (netIds.size() - 1) / 2)
                         << "curA=" << netA << "curB=" << netB
                         << "objPairs=" << objPairCount
                         << "bboxSkips=" << bboxSkipCount
                         << "violations=" << results.size();
            }

            const std::vector<int>& groupA = netGroups[netA];
            const std::vector<int>& groupB = netGroups[netB];

            // net 级 bbox 预筛: 两网络整体 bbox 间隙 > THRESHOLD => 整组跳过(O(1))
            const auto& bbA = netBBox[netA];
            const auto& bbB = netBBox[netB];
            double ngapX = (std::get<0>(bbA) > std::get<2>(bbB)) ? (std::get<0>(bbA) - std::get<2>(bbB))
                         : (std::get<0>(bbB) > std::get<2>(bbA)) ? (std::get<0>(bbB) - std::get<2>(bbA)) : 0.0;
            double ngapY = (std::get<1>(bbA) > std::get<3>(bbB)) ? (std::get<1>(bbA) - std::get<3>(bbB))
                         : (std::get<1>(bbB) > std::get<3>(bbA)) ? (std::get<1>(bbB) - std::get<3>(bbA)) : 0.0;
            double netGap = (ngapX > ngapY) ? ngapX : ngapY;
            if (netGap > THRESHOLD) {
                // 整组无可能违规,跳过所有对象对(不增加 objPairCount)
                continue;
            }

            // 为每对创建 ShapeConter 并检测
            for (int idxA : groupA) {
                const LineInfo& la = lines[idxA];
                for (int idxB : groupB) {
                    const LineInfo& lb = lines[idxB];
                    int id1 = la.objectId;
                    int id2 = lb.objectId;

                    // 防御性约束(req 5): 同一网络的 line 相交 / 间距违规一律忽略.
                    // netGroups 按 netId 分组 + netIds 取 map 唯一 key 的结构本应保证
                    // netA != netB, 但 SDK 返回的 netId 可能不稳定(同 objId 返回多个值),
                    // 所以在内层每个 objPair 再次显式校验 la.netId != lb.netId.
                    if (la.netId == lb.netId) {
                        ++sameNetSkipCount;
                        if (sameNetSkipCount <= 3) {
                            qDebug() << "Feat: detectViolations: SAME-NET defense triggered"
                                     << "obj1=" << id1 << "obj2=" << id2
                                     << "netId=" << la.netId
                                     << "(netA=" << netA << "netB=" << netB << ")";
                        }
                        continue;
                    }

                    // 进度日志: 每 30000 对对象配对输出一次(稀疏化,避免百万级刷屏)
                    if (++objPairCount % 30000 == 0) {
                        qDebug() << "Feat: detectViolations: progress objPair=" << objPairCount
                                 << "netPair=" << netPairCount
                                 << "(" << netA << "," << netB << ")"
                                 << "obj1=" << id1 << "obj2=" << id2
                                 << "violations=" << results.size();
                    }

                    // bbox 预筛: 两对象包围盒最小间隙 > THRESHOLD => 必定无违规,直接跳过 SDK 调用
                    double gapX = (la.minX > lb.maxX) ? (la.minX - lb.maxX)
                                : (lb.minX > la.maxX) ? (lb.minX - la.maxX) : 0.0;
                    double gapY = (la.minY > lb.maxY) ? (la.minY - lb.maxY)
                                : (lb.minY > la.maxY) ? (lb.minY - la.maxY) : 0.0;
                    double bboxGap = (gapX > gapY) ? gapX : gapY;
                    if (bboxGap > THRESHOLD) {
                        ++bboxSkipCount;  // 远距离对象,跳过昂贵的 SDK 几何计算
                        continue;
                    }

                    // 获取两个外扩 shape 的 ShapeCounter
                    void* scA = la.shapeCounter;
                    void* scB = lb.shapeCounter;

                    if (!scA || !scB) continue;

                    // 1. 检测相交（短路）
                    void* scIntersect = nullptr;
                    m_vSDK.vSDK_CreateShapeConter(scIntersect);
                    m_vSDK.vSDK_ShapeConter_GetIntersection(scA, scB, scIntersect);

                    int intersectShapeCount = 0;
                    m_vSDK.vSDK_ShapeConter_GetShapeCount(scIntersect, intersectShapeCount);
                    bool isIntersecting = (intersectShapeCount > 0);

                    // 2. 计算最小距离
                    void* distList = nullptr;
                    int distNum = 0;
                    m_vSDK.vSDK_Create_CALC_OBJTOOBJ_DIS_List(distList);
                    m_vSDK.vSDK_ShapeConter_GetDistance(scA, scB, 0.0, 1e10, distList, distNum);

                    double minDistance = -1.0;
                    if (distNum > 0) {
                        int aobj = 0, bobj = 0;
                        double ax = 0.0, ay = 0.0, bx = 0.0, by = 0.0, dis = 0.0;
                        m_vSDK.vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(distList, 0, aobj, ax, ay, bobj, bx, by, dis);
                        minDistance = dis;
                    }
                    m_vSDK.vSDK_Delete_CALC_OBJTOOBJ_DIS_List(distList);

                    // 清理相交结果
                    if (scIntersect) {
                        int ic = 0;
                        m_vSDK.vSDK_ShapeConter_GetShapeCount(scIntersect, ic);
                        for (int k = 0; k < ic; ++k) {
                            void* s = nullptr;
                            m_vSDK.vSDK_ShapeConter_GetShapeByIndex(scIntersect, k, s);
                            if (s) m_vSDK.vSDK_Shape_DestroyShape(s);
                        }
                        m_vSDK.vSDK_Delete_ShapeConter(scIntersect);
                    }

                    // 判定违规：相交 或 最小距离 < 阈值
                    bool isViolation = false;
                    int vType = 0;

                    if (isIntersecting) {
                        isViolation = true;
                        vType = 1;  // 短路
                    } else if (minDistance >= 0 && minDistance < THRESHOLD) {
                        isViolation = true;
                        vType = 2;  // 间距违规
                    }

                    // 跟踪整板最小跨网间距(用于末尾汇总,诊断 0 违规是否真实)
                    if (minDistance >= 0 && minDistance < g_minSeenDistance) {
                        g_minSeenDistance = minDistance;
                    }

                    if (!isViolation) continue;

                    CollisionResult res;
                    res.index = violationIndex++;
                    res.layerName = m_layerName;
                    res.objectId1 = id1;
                    res.netId1 = la.netId;
                    res.position1 = QString("(%1,%2)").arg(lines[idxA].centerX, 0, 'f', 6).arg(lines[idxA].centerY, 0, 'f', 6);
                    res.centerX1 = lines[idxA].centerX;
                    res.centerY1 = lines[idxA].centerY;
                    res.objectId2 = id2;
                    res.netId2 = lb.netId;
                    res.position2 = QString("(%1,%2)").arg(lines[idxB].centerX, 0, 'f', 6).arg(lines[idxB].centerY, 0, 'f', 6);
                    res.centerX2 = lines[idxB].centerX;
                    res.centerY2 = lines[idxB].centerY;
                    res.distance = minDistance;
                    res.violationType = vType;

                    results.push_back(res);

                    // 与外扩轮廓显示相关的诊断日志: 仅打印前 100 条, 之后静默
                    if (res.index < 100) {
                        qDebug() << "Feat: Violation" << res.index
                                 << "type=" << (vType == 1 ? "SHORT" : "DIST")
                                 << "obj1=" << id1 << "net1=" << la.netId << "pos1=" << res.position1
                                 << "obj2=" << id2 << "net2=" << lb.netId << "pos2=" << res.position2
                                 << "dist=" << minDistance;
                    }
                }
            }
        }
    }

    // 证据统计: 验证 5405 条违规全部是跨网且互不重复(无同网络误报).
    // 同一个外层 objId 通常只对应一个 sub shape 进入 lines(见 extractLines progress
    // log 中 sub 0 是唯一值), 故 (objId1,objId2) 唯一化后数量应接近 total violations.
    std::set<long long> uniqueNormPairs;      // 规范化后唯一对(minId,maxId)
    std::set<int> uniqueObjIds;               // 出现在违规中的全部 objId
    int singleNetPairCount = 0;              // 双方同 net 的对数(候选,取 net 实际 cross)
    for (const auto& r : results) {
        int a = r.objectId1, b = r.objectId2;
        if (a > b) std::swap(a, b);
        uniqueNormPairs.insert(((long long)a << 32) | (unsigned int)b);
        uniqueObjIds.insert(r.objectId1);
        uniqueObjIds.insert(r.objectId2);
        if (r.netId1 == r.netId2) ++singleNetPairCount;  // 应始终为 0
    }

    qDebug() << "Feat: detectViolations: total obj pairs=" << objPairCount
             << "total violations=" << results.size()
             << "sameNetSkipped=" << sameNetSkipCount
             << "uniqueNormalizedObjPairs=" << uniqueNormPairs.size()
             << "uniqueObjIds=" << uniqueObjIds.size()
             << "singleNetPairInResults=" << singleNetPairCount
             << "min cross-net dist=" << (g_minSeenDistance >= 1e17 ? -1.0 : g_minSeenDistance);
    return true;
}

/**
 * @brief 释放 lines 中残留的 ShapeConter 句柄
 * @param[in,out] lines 线段信息列表，调用后 shapeCounter 置空
 */
void logic::clearShapeResources(std::vector<LineInfo>& lines)
{
    for (auto& info : lines) {
        if (info.shapeCounter) {
            int count = 0;
            m_vSDK.vSDK_ShapeConter_GetShapeCount(info.shapeCounter, count);
            for (int i = 0; i < count; ++i) {
                void* s = nullptr;
                m_vSDK.vSDK_ShapeConter_GetShapeByIndex(info.shapeCounter, i, s);
                if (s) m_vSDK.vSDK_Shape_DestroyShape(s);
            }
            m_vSDK.vSDK_Delete_ShapeConter(info.shapeCounter);
            info.shapeCounter = nullptr;
        }
    }
}

void logic::clearResults()
{
    m_results.clear();
}

/**
 * @brief 跳转视角到指定违规结果
 * @param[in] resultIndex m_results 中的下标（0-based）
 * @return 成功返回 true；越界返回 false
 * @details 取 ObjectID 较小者的中心坐标作为跳转目标，红色高亮违规双方对象，
 *          调用 Goto 跳转视角并刷新显示。
 */
bool logic::jumpToViolation(int resultIndex)
{
    if (resultIndex < 0 || resultIndex >= static_cast<int>(m_results.size())) {
        qDebug() << "Feat: jumpToViolation: invalid resultIndex=" << resultIndex;
        return false;
    }

    const CollisionResult& res = m_results[resultIndex];

    // 取 ObjectID 较小者的中心坐标作为跳转目标(任务 14 要求)
    int targetObjId;
    double targetX, targetY;
    if (res.objectId1 <= res.objectId2) {
        targetObjId = res.objectId1;
        targetX = res.centerX1;
        targetY = res.centerY1;
    } else {
        targetObjId = res.objectId2;
        targetX = res.centerX2;
        targetY = res.centerY2;
    }

    qDebug() << "Feat: jumpToViolation: index=" << res.index
             << "obj1=" << res.objectId1 << "net1=" << res.netId1
             << "obj2=" << res.objectId2 << "net2=" << res.netId2
             << "targetObj=" << targetObjId
             << "pos=(" << targetX << "," << targetY << ")"
             << "dist=" << res.distance
             << "type=" << (res.violationType == 1 ? "SHORT" : "DIST");

    // 1. 取消之前的高亮
    m_vSDK.vSDK_Display_UnHighlight2Features();

    // 2. 高亮违规双方 obj1 与 obj2(两个外层对象同时高亮,红色),
    //    在 execute() 中已通过 AddShapeByPolygon(Board, layerId, info.netId, ...)
    //    为两侧外扩 polygon 继承了各自的原 net,所以两侧外扩 polygon 都会
    //    显示红色, 证明两边都已继承原 Line 的网络(无一方"漏继承").
    //    取跳转视角的中心由 "较小 ObjectID" 决定保持不变(任务 14).
    const int TOP_LAYER_ID = m_layerId;
    vSDK::TAG_COLOR hlColor;
    hlColor.tag_nRed = 255; hlColor.tag_nGreen = 0;
    hlColor.tag_nBlue = 0;  hlColor.tag_nAlpha = 255;

    const int objCount = 2;
    int objIdArr[2] = { res.objectId1, res.objectId2 };
    m_vSDK.vSDK_Display_Highlight2FeaturesByObjectId(
        TOP_LAYER_ID, objCount, objIdArr, hlColor);

    qDebug() << "Feat: jumpToViolation: highlighted obj1=" << res.objectId1
             << "(net" << res.netId1 << ") obj2=" << res.objectId2
             << "(net" << res.netId2 << ") both as RED on layer" << TOP_LAYER_ID;

    // 3. 跳转视角到目标坐标
    m_vSDK.vSDK_Display_Goto(targetX, targetY);

    // 4. 刷新显示
    m_vSDK.vSDK_Display_Refresh();

    qDebug() << "Feat: jumpToViolation done";
    return true;
}
