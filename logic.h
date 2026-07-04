#ifndef LOGIC_H
#define LOGIC_H

#include "vSDK.h"
#include <QObject>
#include <QString>
#include <vector>
#include <set>
#include <utility>

/**
 * @brief 线段图形信息结构体
 */
struct LineInfo {
    int objectId = -1;
    int netId = 0;
    double startX = 0.0, startY = 0.0;
    double endX = 0.0, endY = 0.0;
    double width = 0.0;
    double centerX = 0.0, centerY = 0.0;
    double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
    void* shapeCounter = nullptr;
};

/**
 * @brief 违规检测结果结构体
 */
struct CollisionResult {
    int index = 0;
    QString layerName;
    int objectId1 = -1;
    int netId1 = 0;
    QString position1;
    double centerX1 = 0.0, centerY1 = 0.0;
    int objectId2 = -1;
    int netId2 = 0;
    QString position2;
    double centerX2 = 0.0, centerY2 = 0.0;
    double distance = 0.0;
    int violationType = 0;
};

/**
 * @brief 核心业务逻辑类（任务二：跨网络间距与短路违规检测）
 */
class logic : public QObject
{
    Q_OBJECT

public:
    explicit logic(QWidget* parent = nullptr);
    ~logic();

    bool execute();
    int run();

    // 跳转定位到指定违规检测结果(取 ObjectID 较小者的中心坐标)
    // resultIndex: m_results 中的下标(0-based)
    bool jumpToViolation(int resultIndex);

    const std::vector<CollisionResult>& results() const { return m_results; }
    QString lastError() const { return m_lastError; }

private:
    void* JOB_PTR = nullptr;
    void* PCB_PTR = nullptr;
    void* BOARD_PTR = nullptr;
    vSDK m_vSDK;

    QString m_dllPath;
    int m_layerId = -1;
    QString m_layerName;
    std::vector<CollisionResult> m_results;
    QString m_lastError;
    // 已加进层显示的外扩 ShapeConter 句柄, 需保持存活(SDK 不深拷贝 shape),
    // 直到下一次 execute 或析构时才清理。
    std::vector<void*> m_outlineShapeConters;

    bool initSDK();  // 声明缺失的方法
    int findTopLayerId();
    bool extractLines(int layerId, std::vector<LineInfo>& lines);
    bool detectViolations(const std::vector<LineInfo>& lines, std::vector<CollisionResult>& results);
    void clearShapeResources(std::vector<LineInfo>& lines);
    void clearResults();

    static int s_layerObjectCount;
};

#endif // LOGIC_H
