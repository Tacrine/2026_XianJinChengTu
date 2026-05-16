#include "logic.h"
#include "interface.h"
#include "toolraattri.h"
#include <QDebug>
#include <QApplication>
#include <QFileInfo>
#include <set>
#include <utility>

#ifndef PI
#define PI 3.14159265358979323846
#endif

/**
 * @brief 构造函数
 * @param[in] parent 父对象指针
 * @details 仅调用 QObject 基类构造函数，未初始化任何 vSDK 资源。
 */
logic::logic(QWidget* parent) : QObject(parent)
{
}

/**
 * @brief 析构函数
 * @details 调用 clearResults(m_results) 确保所有 ShapeCounter 资源被释放，
 *          防止内存泄漏。
 */
logic::~logic()
{
    clearResults(m_results);
}

/**
 * @brief 启动界面
 * @return 固定返回 0
 * @details 将父对象转换为 QWidget，创建 Interface 实例并传入 DLL 路径。
 *          设置 Qt::WA_DeleteOnClose 属性后显示窗口。
 */
int logic::run()
{
    Interface* w = new Interface(qobject_cast<QWidget*>(parent()), m_dllPath);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->show();
    return 0;
}

/**
 * @brief 执行业务主流程
 * @return true 成功，false 失败
 * @details 按以下顺序执行：
 *          1. 清空上次结果与错误信息。
 *          2. initSDK：初始化 vSDK 并获取 JOB_PTR / PCB_PTR / BOARD_PTR。
 *          3. checkLayerExists：若 CustomLayer 已存在则报错退出（避免重复创建）。
 *          4. findGerberLayer：查找名称含 "SPT" 的层，获取 layerId 与 layerName。
 *          5. extractGraphics：提取该层所有 Circle/Rectangle 图形信息。
 *          6. 若图形为空则返回失败。
 *          7. detectCollisions：执行碰撞检测，计算相交面积覆盖比例。
 *          8. 创建 CustomLayer 并将所有相交 ShapeCounter 写入该层。
 *          9. 将检测结果移入 m_results。
 * @retval true 全部步骤成功
 * @retval false 任一中间步骤失败，m_lastError 记录原因
 */
bool logic::execute()
{
    qDebug() << "Feat: === execute start ===";

    clearResults(m_results);
    m_lastError.clear();

    if (!initSDK()) {
        qDebug() << "Feat: initSDK failed";
        m_lastError = "vSDK initialization failed";
        return false;
    }
    qDebug() << "Feat: initSDK success";

    if (checkLayerExists("CustomLayer")) {
        qDebug() << "Feat: CustomLayer already exists, aborting";
        m_lastError = "CustomLayer already exists!";
        return false;
    }
    qDebug() << "Feat: CustomLayer check passed";

    QString layerName;
    int layerId = findGerberLayer(layerName);
    if (layerId < 0) {
        qDebug() << "Feat: findGerberLayer failed";
        m_lastError = "SPT.gbr layer not found in current project";
        return false;
    }
    m_gerberLayerId = layerId;
    m_layerName = layerName;
    qDebug() << "Feat: findGerberLayer success, layerId=" << layerId << "name=" << layerName;

    std::vector<GraphicInfo> graphics;
    if (!extractGraphics(layerId, graphics)) {
        qDebug() << "Feat: extractGraphics failed";
        m_lastError = "Graphic extraction failed";
        return false;
    }
    qDebug() << "Feat: extractGraphics success, count=" << graphics.size();

    if (graphics.empty()) {
        m_lastError = "No Circle or Rectangle graphics found";
        return false;
    }

    std::vector<CollisionResult> results;
    if (!detectCollisions(graphics, results)) {
        qDebug() << "Feat: detectCollisions failed";
        m_lastError = "Collision detection failed";
        return false;
    }
    qDebug() << "Feat: detectCollisions success, collision count=" << results.size();

    int customLayerId = -1;
    toolraattri::board_createLayer(BOARD_PTR, customLayerId, "CustomLayer");
    qDebug() << "Feat: board_createLayer returned customLayerId=" << customLayerId;
    if (customLayerId > 0) {
        m_vSDK.vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true);
        for (const auto& res : results) {
            if (res.intersectShapeCounter)
                toolraattri::layerid_addShapeCounter(BOARD_PTR, customLayerId, res.intersectShapeCounter);
        }
        m_vSDK.vSDK_Display_ReloadLayer(customLayerId, true);
        qDebug() << "Feat: CustomLayer created and shapes added";
    }

    m_results = std::move(results);
    qDebug() << "Feat: === execute end ===";
    return true;
}

/**
 * @brief 初始化 vSDK 环境
 * @return true 成功，false 失败
 * @details 依次调用：
 *          1. vSDK_Init：传入应用程序目录路径初始化 SDK。
 *          2. vSDK_GetCurrentJob：获取当前作业句柄 JOB_PTR。
 *          3. vSDK_Job_GetCurrentPcb：从 Job 获取 PCB 句柄 PCB_PTR。
 *          4. vSDK_Pcb_GetBoard：从 PCB 获取 Board 句柄 BOARD_PTR。
 *          每一步均检查结果是否为 1，任一失败即返回 false。
 * @retval true 所有指针均成功获取
 * @retval false 初始化链中某一步返回非 1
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

    return true;
}

/**
 * @brief 检查层是否已存在
 * @param[in] layerName 待检查的层名称
 * @return true 已存在，false 不存在或查询失败
 * @details 遍历 Board 中所有层：
 *          1. 获取层总数。
 *          2. 逐层通过 vSDK_Board_GetLayerByIndex 获取层指针。
 *          3. 通过 vSDK_Layer_GetLayerName 获取层名并与 layerName 进行 strcmp 比对。
 *          4. 若匹配则返回 true。
 */
bool logic::checkLayerExists(const QString& layerName)
{
    int layerCount = 0;
    int result = m_vSDK.vSDK_Board_GetLayerListCount(BOARD_PTR, layerCount);
    if (result != 1) {
        qDebug() << "Feat: checkLayerExists: get layer list failed, result=" << result;
        return false;
    }

    QByteArray targetBa = layerName.toUtf8();
    qDebug() << "Feat: checkLayerExists: total layers=" << layerCount << ", search=" << layerName;

    for (int i = 0; i < layerCount; ++i) {
        void* layer = nullptr;
        result = m_vSDK.vSDK_Board_GetLayerByIndex(BOARD_PTR, i, layer);
        if (result != 1 || !layer) continue;

        char* name = nullptr;
        result = m_vSDK.vSDK_Layer_GetLayerName(layer, name);
        if (name) {
            qDebug() << "Feat:   layer" << i << "name=" << name;
            if (strcmp(name, targetBa.data()) == 0) {
                qDebug() << "Feat: checkLayerExists: matched!";
                return true;
            }
        }
    }
    qDebug() << "Feat: checkLayerExists: not found";
    return false;
}

/**
 * @brief 查找 SPT Gerber 层
 * @param[out] outLayerName 若找到，接收该层名称（取 QFileInfo::fileName 简化名）
 * @return 层 ID（>0），未找到返回 -1
 * @details 遍历 Board 所有层，通过 vSDK_Layer_GetLayerName 获取名称。
 *          使用 QString::contains("SPT", Qt::CaseInsensitive) 进行大小写不敏感匹配。
 *          匹配成功后通过 vSDK_Layer_GetLayerID 读取层 ID，并将文件名部分写入 outLayerName。
 */
int logic::findGerberLayer(QString& outLayerName)
{
    int layerCount = 0;
    int result = m_vSDK.vSDK_Board_GetLayerListCount(BOARD_PTR, layerCount);
    if (result != 1) return -1;

    for (int i = 0; i < layerCount; ++i) {
        void* layer = nullptr;
        result = m_vSDK.vSDK_Board_GetLayerByIndex(BOARD_PTR, i, layer);
        if (result != 1 || !layer) continue;

        char* name = nullptr;
        result = m_vSDK.vSDK_Layer_GetLayerName(layer, name);
        if (name) {
            QString qName = QString::fromUtf8(name);
            qDebug() << "Feat: findGerberLayer: layer" << i << "name=" << qName;
            if (qName.contains("SPT", Qt::CaseInsensitive)) {
                int layerId = -1;
                m_vSDK.vSDK_Layer_GetLayerID(layer, layerId);
                outLayerName = QFileInfo(qName).fileName();
                qDebug() << "Feat: findGerberLayer: matched layerId=" << layerId << "fileName=" << outLayerName;
                return layerId;
            }
        }
    }
    return -1;
}

/**
 * @brief 提取指定层的图形信息
 * @param[in] layerId 目标层 ID
 * @param[out] graphics 提取出的 GraphicInfo 列表
 * @return true 提取成功，false 提取失败
 * @details 提取流程：
 *          1. 加载目标层。
 *          2. 获取层内对象总数 objCount。
 *          3. 对每个对象索引 i：
 *             a. 首先尝试直接获取 shape 指针。
 *             b. 若失败，创建 ShapeCounter 并通过 vSDK_Layer_GetLayerObjectToShapeConter 间接获取。
 *             c. 若仍失败则跳过该对象。
 *          4. 获取 shapeType，若为 "Circle" 则读取圆心、直径并计算面积（PI*r^2）。
 *             若为 "Rectangle" 则读取中心、长宽并计算面积（length*width）。
 *             其他类型记录包围盒与面积，shapeType 置 0。
 *          5. 统一读取包围盒，销毁 shape，将 GraphicInfo 加入列表。
 * @note objectId 统一设置为 i+1，与层内对象索引一致。
 */
bool logic::extractGraphics(int layerId, std::vector<GraphicInfo>& graphics)
{
    m_vSDK.vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, layerId);

    int objCount = 0;
    int result = m_vSDK.vSDK_Layer_GetLayerObjectCount(BOARD_PTR, layerId, objCount);
    if (result != 1) return false;

    for (int i = 0; i < objCount; ++i) {
        void* shape = nullptr;
        int mirror = 0, dcodeId = -1;
        double angle = 0.0;

        result = m_vSDK.vSDK_Layer_GetLayerObjectShapeByIndex(BOARD_PTR, layerId, i, 0, mirror, angle, dcodeId, shape);
        if (result != 1 || !shape) {
            void* sc = nullptr;
            m_vSDK.vSDK_CreateShapeConter(sc);
            result = m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, i + 1, layerId, i + 1, 0, sc);
            if (result == 1) {
                int scCount = 0;
                m_vSDK.vSDK_ShapeConter_GetShapeCount(sc, scCount);
                if (scCount > 0) {
                    void* scShape = nullptr;
                    m_vSDK.vSDK_ShapeConter_GetShapeByIndex(sc, 0, scShape);
                    if (scShape) shape = scShape;
                }
            }
            m_vSDK.vSDK_Delete_ShapeConter(sc);
            if (!shape) continue;
        }

        char* shapeType = nullptr;
        m_vSDK.vSDK_Shape_GetShapeType(shape, shapeType);
        if (!shapeType) {
            m_vSDK.vSDK_Shape_DestroyShape(shape);
            continue;
        }

        GraphicInfo info;
        info.objectId = i + 1;
        bool posNeg = true, filled = true;

        if (strcmp(shapeType, "Circle") == 0) {
            double x = 0.0, y = 0.0, diameter = 0.0;
            m_vSDK.vSDK_Shape_GetShapeDataByCircle(shape, x, y, diameter, posNeg, filled);
            info.shapeType = 1;
            info.centerX = x;
            info.centerY = y;
            info.diameter = diameter;
            info.area = PI * (diameter / 2.0) * (diameter / 2.0);
        } else if (strcmp(shapeType, "Rectangle") == 0) {
            double cx = 0.0, cy = 0.0, length = 0.0, width = 0.0;
            m_vSDK.vSDK_Shape_GetShapeDataByRectangle(shape, cx, cy, length, width, posNeg, filled);
            info.shapeType = 2;
            info.centerX = cx;
            info.centerY = cy;
            info.length = length;
            info.width = width;
            info.area = length * width;
        } else {
            info.shapeType = 0;
            m_vSDK.vSDK_Shape_GetShapeBox(shape, info.minX, info.minY, info.maxX, info.maxY);
            m_vSDK.vSDK_Shape_GetShapeArea(shape, info.area);
            info.centerX = (info.minX + info.maxX) / 2.0;
            info.centerY = (info.minY + info.maxY) / 2.0;
            m_vSDK.vSDK_Shape_DestroyShape(shape);
            graphics.push_back(info);
            continue;
        }

        m_vSDK.vSDK_Shape_GetShapeBox(shape, info.minX, info.minY, info.maxX, info.maxY);
        m_vSDK.vSDK_Shape_DestroyShape(shape);
        graphics.push_back(info);
    }

    return true;
}

/**
 * @brief 碰撞检测与覆盖比例计算
 * @param[in] graphics 提取的图形信息列表
 * @param[out] results 输出的碰撞结果列表
 * @return true 检测完成（当前实现恒返回 true）
 * @details 核心算法步骤如下：
 *          1. 重新加载目标层。
 *          2. 将所有对象按奇偶 ID 分别加入 sc1 与 sc2 两个 ShapeCounter。
 *          3. 调用 vSDK_ShapeConter_GetTouch 获取所有空间接触对 touchList。
 *          4. 使用 std::set<std::pair<int,int>> processedPairs 去重，避免同一对对象重复输出。
 *          5. 构建 gidMap（vector 索引为 objectId），快速定位 GraphicInfo。
 *          6. 遍历每个接触对：
 *             a. 读取 Aobj、Bobj，排除 id1 == id2 的自碰撞。
 *             b. 使用 qMin/qMax 规范化键值，检查 processedPairs。
 *             c. 通过 gidMap 获取 GraphicInfo 指针，若任一缺失则跳过。
 *             d. 为两个对象分别创建临时 ShapeCounter（tempSc1/tempSc2）。
 *             e. 调用 vSDK_ShapeConter_GetIntersection 获取相交形状 scIntersect。
 *             f. 通过 calcShapeCounterArea 计算相交面积 intersectArea。
 *             g. 计算并集面积 unionArea = ga->area + gb->area - intersectArea。
 *             h. 若 unionArea > 1e-12，coverage = (intersectArea / unionArea) * 100.0。
 *             i. 填充 CollisionResult，若相交面积大于 1e-12 则保留 scIntersect 句柄。
 *             j. 清理临时 ShapeCounter，若 scIntersect 未被接管则销毁。
 *          7. 清理 sc1、sc2、touchList。
 * @note 奇偶分离是为了利用 vSDK 的批量接触检测接口；processedPairs 保证结果唯一性。
 */
bool logic::detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results)
{
    m_vSDK.vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, m_gerberLayerId);

    int objCount = -1;
    m_vSDK.vSDK_Layer_GetLayerObjectCount(BOARD_PTR, m_gerberLayerId, objCount);
    qDebug() << "Feat: layer object count=" << objCount;

    void* sc1 = nullptr;
    void* sc2 = nullptr;
    m_vSDK.vSDK_CreateShapeConter(sc1);
    m_vSDK.vSDK_CreateShapeConter(sc2);

    for (int i = 0; i < objCount; ++i) {
        int objId = i + 1;
        if (objId % 2 == 1)
            m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, objId, m_gerberLayerId, objId, 0, sc1);
        else
            m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, objId, m_gerberLayerId, objId, 0, sc2);
    }

    void* touchList = nullptr;
    int touchNum = -1;
    m_vSDK.vSDK_Create_CALC_OBJTOOBJ_DIS_List(touchList);
    m_vSDK.vSDK_ShapeConter_GetTouch(sc1, sc2, touchList, touchNum);
    qDebug() << "Feat: GetTouch result num=" << touchNum;

    std::set<std::pair<int, int>> processedPairs;
    int collisionIndex = 1;

    std::vector<const GraphicInfo*> gidMap(objCount + 1, nullptr);
    for (const auto& g : graphics)
        gidMap[g.objectId] = &g;

    for (int i = 0; i < touchNum; ++i) {
        int Aobj = -1, Bobj = -1;
        double a, b, c, d, dis;
        m_vSDK.vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(touchList, i, Aobj, a, b, Bobj, c, d, dis);

        int id1 = Bobj;
        int id2 = Aobj;
        if (id1 == id2) continue;

        auto pairKey = std::make_pair(qMin(id1, id2), qMax(id1, id2));
        if (processedPairs.count(pairKey)) continue;
        processedPairs.insert(pairKey);

        const GraphicInfo* ga = gidMap[id1];
        const GraphicInfo* gb = gidMap[id2];
        if (!ga || !gb) continue;

        void* tempSc1 = nullptr;
        void* tempSc2 = nullptr;
        m_vSDK.vSDK_CreateShapeConter(tempSc1);
        m_vSDK.vSDK_CreateShapeConter(tempSc2);
        m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, id1, m_gerberLayerId, id1, 0, tempSc1);
        m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, id2, m_gerberLayerId, id2, 0, tempSc2);

        void* scIntersect = nullptr;
        m_vSDK.vSDK_CreateShapeConter(scIntersect);
        m_vSDK.vSDK_ShapeConter_GetIntersection(tempSc1, tempSc2, scIntersect);

        double intersectArea = calcShapeCounterArea(scIntersect);
        double unionArea = ga->area + gb->area - intersectArea;
        double ratio = 0.0;
        if (unionArea > 1e-12)
            ratio = (intersectArea / unionArea) * 100.0;

        CollisionResult res;
        res.index = collisionIndex++;
        res.layerName = m_layerName;
        res.objectId1 = id1;
        res.position1 = QString("(%1,%2)").arg(ga->centerX, 0, 'f', 6).arg(ga->centerY, 0, 'f', 6);
        res.objectId2 = id2;
        res.position2 = QString("(%1,%2)").arg(gb->centerX, 0, 'f', 6).arg(gb->centerY, 0, 'f', 6);
        res.coverage = ratio;

        if (intersectArea > 1e-12) {
            res.intersectShapeCounter = scIntersect;
            scIntersect = nullptr;
        }

        results.push_back(res);

        qDebug() << "Feat: Collision" << res.index
                 << "- ObjectID_1=" << id1 << "Pos_1=" << res.position1
                 << "ObjectID_2=" << id2 << "Pos_2=" << res.position2
                 << "Coverage=" << QString("%1%").arg(res.coverage, 0, 'f', 2);

        if (scIntersect) {
            clearShapeCounterShapes(scIntersect);
            m_vSDK.vSDK_Delete_ShapeConter(scIntersect);
        }
        m_vSDK.vSDK_Delete_ShapeConter(tempSc1);
        m_vSDK.vSDK_Delete_ShapeConter(tempSc2);
    }

    qDebug() << "Feat: detectCollisions collisionCount=" << results.size() << "totalTouch=" << touchNum;

    m_vSDK.vSDK_Delete_ShapeConter(sc1);
    m_vSDK.vSDK_Delete_ShapeConter(sc2);
    m_vSDK.vSDK_Delete_CALC_OBJTOOBJ_DIS_List(touchList);

    return true;
}

/**
 * @brief 计算 ShapeCounter 总面积
 * @param[in] shapeCounter 形状计数器句柄
 * @return 所有 shape 面积之和；若句柄为空返回 0.0
 * @details 遍历 ShapeCounter 中每个 shape：
 *          1. 通过 vSDK_ShapeConter_GetShapeByIndex 获取 shape。
 *          2. 调用 vSDK_Shape_GetShapeArea 读取面积并累加。
 *          3. 调用 vSDK_Shape_DestroyShape 销毁临时 shape。
 */
double logic::calcShapeCounterArea(void* shapeCounter)
{
    if (!shapeCounter) return 0.0;
    int count = 0;
    m_vSDK.vSDK_ShapeConter_GetShapeCount(shapeCounter, count);
    double total = 0.0;
    for (int i = 0; i < count; ++i) {
        void* shape = nullptr;
        m_vSDK.vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        if (shape) {
            double area = 0.0;
            m_vSDK.vSDK_Shape_GetShapeArea(shape, area);
            total += area;
            m_vSDK.vSDK_Shape_DestroyShape(shape);
        }
    }
    return total;
}

/**
 * @brief 清空结果向量并释放 ShapeCounter 资源
 * @param[in,out] results 碰撞结果向量
 * @details 对每个 CollisionResult：
 *          1. 若 intersectShapeCounter 非空，调用 clearShapeCounterShapes 销毁内部 shape。
 *          2. 调用 vSDK_Delete_ShapeConter 释放 ShapeCounter 本身。
 *          3. 将指针置空。
 *          最后清空 results 向量。
 */
void logic::clearResults(std::vector<CollisionResult>& results)
{
    for (auto& res : results) {
        if (res.intersectShapeCounter) {
            clearShapeCounterShapes(res.intersectShapeCounter);
            m_vSDK.vSDK_Delete_ShapeConter(res.intersectShapeCounter);
            res.intersectShapeCounter = nullptr;
        }
    }
    results.clear();
}

/**
 * @brief 清空 ShapeCounter 内所有 shape
 * @param[in] shapeCounter 形状计数器句柄
 * @details 遍历 ShapeCounter，对每个 shape 调用 vSDK_Shape_DestroyShape。
 *          本方法不释放 ShapeCounter 本身，仅销毁其包含的 shape。
 * @note 若 shapeCounter 为空则直接返回。
 */
void logic::clearShapeCounterShapes(void* shapeCounter)
{
    if (!shapeCounter) return;
    int count = 0;
    m_vSDK.vSDK_ShapeConter_GetShapeCount(shapeCounter, count);
    for (int i = 0; i < count; ++i) {
        void* shape = nullptr;
        m_vSDK.vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        if (shape)
            m_vSDK.vSDK_Shape_DestroyShape(shape);
    }
}
