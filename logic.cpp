#include "logic.h"
#include "interface.h"
#include "toolraattri.h"
#include <QDebug>
#include <QApplication>
#include <QFileInfo>
#include <cmath>
#include <set>
#include <utility>

#ifndef PI
#define PI 3.14159265358979323846
#endif

/**
 * @brief 构造函数
 * @param parent 父窗口指针
 */
logic::logic(QWidget* parent) : QObject(parent)
{
}

/**
 * @brief 析构函数
 */
logic::~logic()
{
    clearResults(m_results);
}

/**
 * @brief 兼容旧入口：创建并显示 Interface 窗口
 * @return 固定返回 0
 */
int logic::run()
{
    Interface* w = new Interface(qobject_cast<QWidget*>(parent()), m_dllPath);
    w->setAttribute(Qt::WA_DeleteOnClose);
    w->show();
    return 0;
}

/**
 * @brief 执行主流程
 * @details 依次完成 SDK 初始化、层检查、图形提取、碰撞检测、重叠图形写入自定义层
 * @return true 成功，false 失败
 */
bool logic::execute()
{
    qDebug() << "Feat: === execute start ===";

    clearResults(m_results);
    m_results.clear();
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
        addOverlapShapesToLayer(results, customLayerId);
        m_vSDK.vSDK_Display_ReloadLayer(customLayerId, true);
        qDebug() << "Feat: CustomLayer created and shapes added";
    }

    m_results = std::move(results);
    qDebug() << "Feat: === execute end ===";
    return true;
}

/**
 * @brief 初始化 vSDK 并获取当前 Job / PCB / Board 句柄
 * @return true 初始化成功，false 失败
 */
bool logic::initSDK()
{
    QString exePath = QApplication::applicationDirPath();
    int result = m_vSDK.vSDK_Init(exePath.toStdString().c_str());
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
 * @brief 检查指定名称的层是否已存在
 * @param layerName 层名
 * @return true 已存在，false 不存在或查询失败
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
 * @brief 查找包含 "SPT" 的 Gerber 层
 * @param outLayerName 输出匹配到的层名
 * @return 层 ID，未找到返回 -1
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
                QFileInfo fi(qName);
                outLayerName = fi.fileName();
                qDebug() << "Feat: findGerberLayer: matched layerId=" << layerId << "fileName=" << outLayerName;
                return layerId;
            }
        }
    }
    return -1;
}

/**
 * @brief 从指定层提取 Circle 和 Rectangle 图形信息
 * @param layerId 层 ID
 * @param graphics 输出图形列表
 * @return true 提取成功，false 失败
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
                    if (scShape) {
                        shape = scShape;
                    }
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
        info.objIndex = i;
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
 * @brief 格式化坐标为字符串
 * @param x X 坐标
 * @param y Y 坐标
 * @return 格式化后的坐标字符串
 */
static QString formatPosition(double x, double y)
{
    return QString("(%1,%2)").arg(x, 0, 'f', 6).arg(y, 0, 'f', 6);
}

/**
 * @brief 检测图形碰撞并计算重叠覆盖率
 * @param graphics 图形列表
 * @param results 输出碰撞结果列表
 * @return true 检测成功，false 失败
 */
bool logic::detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results)
{
    // 1. 获取元器件数量
    int partCount = -1;
    m_vSDK.vSDK_Board_GetPartListCount(BOARD_PTR, partCount);
    qDebug() << "Feat: part count=" << partCount;

    // 2. 遍历获取所有元器件的外形数据
    for (int i = 0; i < partCount; ++i) {
        void* partPtr = nullptr;
        m_vSDK.vSDK_Board_GetPartByIndex(BOARD_PTR, i, partPtr);
        int partId = -1;
        m_vSDK.vSDK_Pin_GetPinID(partPtr, partId);
        void* packageShapes = nullptr;
        m_vSDK.vSDK_Board_Part_GetPackageShapesByID(BOARD_PTR, partId, packageShapes);
        int shapeCount = -1;
        m_vSDK.vSDK_PackageShapes_GetOutlineShapeCount(packageShapes, shapeCount);
    }

    // 3. 加载层数据
    m_vSDK.vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, m_gerberLayerId);

    // 4. 获取层上对象数量
    int objCount = -1;
    m_vSDK.vSDK_Layer_GetLayerObjectCount(BOARD_PTR, m_gerberLayerId, objCount);
    qDebug() << "Feat: layer object count=" << objCount;

    // 5. 创建两个 ShapeConter
    void* sc1 = nullptr;
    void* sc2 = nullptr;
    m_vSDK.vSDK_CreateShapeConter(sc1);
    m_vSDK.vSDK_CreateShapeConter(sc2);

    // 6. 层上所有对象图形数据存入 ShapeConter（奇数编号入sc1，偶数编号入sc2，保证编号即ObjectID）
    for (int i = 0; i < objCount; ++i) {
        int objId = i + 1;
        if (objId % 2 == 1) {
            m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, objId, m_gerberLayerId, objId, 0, sc1);
        } else {
            m_vSDK.vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, objId, m_gerberLayerId, objId, 0, sc2);
        }
    }

    // 7. 初始化记录碰撞结果的数组
    void* touchList = nullptr;
    int touchNum = -1;
    m_vSDK.vSDK_Create_CALC_OBJTOOBJ_DIS_List(touchList);

    // 8. 计算碰撞
    m_vSDK.vSDK_ShapeConter_GetTouch(sc1, sc2, touchList, touchNum);
    qDebug() << "Feat: GetTouch result num=" << touchNum;

    // 9. 获取碰撞结果
    std::set<std::pair<int, int>> processedPairs;
    int collisionIndex = 1;

    for (int i = 0; i < touchNum; ++i) {
        int Aobj = -1, Bobj = -1;
        double Axmindis = 0, Aymindis = 0, Bxmindis = 0, Bymindis = 0, Dis = 0;
        m_vSDK.vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(touchList, i, Aobj, Axmindis, Aymindis, Bobj, Bxmindis, Bymindis, Dis);

        // Aobj 来自 sc2（偶数），Bobj 来自 sc1（奇数），编号即原始 ObjectID
        int id1 = Bobj;
        int id2 = Aobj;
        if (id1 == id2) continue;

        auto pairKey = std::make_pair(qMin(id1, id2), qMax(id1, id2));
        if (processedPairs.count(pairKey)) continue;
        processedPairs.insert(pairKey);

        const GraphicInfo* ga = nullptr;
        const GraphicInfo* gb = nullptr;
        for (const auto& g : graphics) {
            if (g.objectId == id1) ga = &g;
            if (g.objectId == id2) gb = &g;
        }
        if (!ga || !gb) continue;

        // 计算重合度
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
        if (unionArea > 1e-12) {
            ratio = (intersectArea / unionArea) * 100.0;
        }

        CollisionResult res;
        res.index = collisionIndex++;
        res.layerName = m_layerName;
        res.objectId1 = id1;
        res.position1 = formatPosition(ga->centerX, ga->centerY);
        res.objectId2 = id2;
        res.position2 = formatPosition(gb->centerX, gb->centerY);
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

    // 释放
    m_vSDK.vSDK_Delete_ShapeConter(sc1);
    m_vSDK.vSDK_Delete_ShapeConter(sc2);
    m_vSDK.vSDK_Delete_CALC_OBJTOOBJ_DIS_List(touchList);

    return true;
}

/**
 * @brief 计算 ShapeCounter 中所有图形的总面积
 * @param shapeCounter 形状容器指针
 * @return 总面积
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
 * @brief 将碰撞交集图形添加到指定层
 * @param results 碰撞结果列表
 * @param layerId 目标层 ID
 * @return true 成功
 */
bool logic::addOverlapShapesToLayer(const std::vector<CollisionResult>& results, int layerId)
{
    for (const auto& res : results) {
        if (res.intersectShapeCounter) {
            toolraattri::layerid_addShapeCounter(BOARD_PTR, layerId, res.intersectShapeCounter);
        }
    }
    return true;
}

/**
 * @brief 释放碰撞结果中的资源
 * @param results 碰撞结果列表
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
 * @brief 清空 ShapeCounter 中的所有形状并销毁
 * @param shapeCounter 形状容器指针
 */
void logic::clearShapeCounterShapes(void* shapeCounter)
{
    if (!shapeCounter) return;
    int count = 0;
    m_vSDK.vSDK_ShapeConter_GetShapeCount(shapeCounter, count);
    for (int i = 0; i < count; ++i) {
        void* shape = nullptr;
        m_vSDK.vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        if (shape) {
            m_vSDK.vSDK_Shape_DestroyShape(shape);
        }
    }
}
