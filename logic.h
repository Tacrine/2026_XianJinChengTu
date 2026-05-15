#ifndef LOGIC_H
#define LOGIC_H

#include "vSDK.h"
#include <QObject>
#include <QString>
#include <vector>

/**
 * @brief 图形信息结构体
 * @details 存储从 Gerber 层中提取的单个图形（圆或矩形）的几何属性
 */
struct GraphicInfo {
    int objIndex = -1;      /**< 对象在层中的索引 */
    int objectId = -1;      /**< 对象 ID（通常等于 objIndex + 1） */
    int shapeType = 0;      /**< 图形类型：1=Circle, 2=Rectangle */
    double centerX = 0.0;   /**< 中心 X 坐标 */
    double centerY = 0.0;   /**< 中心 Y 坐标 */
    double diameter = 0.0;  /**< 圆的直径 */
    double length = 0.0;    /**< 矩形长度 */
    double width = 0.0;     /**< 矩形宽度 */
    double minX = 0.0;      /**< 包围盒最小 X */
    double minY = 0.0;      /**< 包围盒最小 Y */
    double maxX = 0.0;      /**< 包围盒最大 X */
    double maxY = 0.0;      /**< 包围盒最大 Y */
    double area = 0.0;      /**< 图形面积 */
};

/**
 * @brief 碰撞结果结构体
 * @details 存储两两图形碰撞检测后的重叠信息
 */
struct CollisionResult {
    int index = 0;                  /**< 碰撞结果序号 */
    QString layerName;              /**< 所在层名 */
    int objectId1 = -1;             /**< 第一个图形对象 ID */
    QString position1;              /**< 第一个图形位置字符串 */
    int objectId2 = -1;             /**< 第二个图形对象 ID */
    QString position2;              /**< 第二个图形位置字符串 */
    double coverage = 0.0;          /**< 重叠覆盖率（百分比） */
    void* intersectShapeCounter = nullptr; /**< 交集形状容器指针 */
};

class Interface; // forward declaration

/**
 * @brief 业务逻辑核心类
 * @details 负责 SDK 初始化、Gerber 层图形提取、碰撞检测及结果生成
 */
class logic : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit logic(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     */
    ~logic();

    /**
     * @brief 执行主流程
     * @return true 成功，false 失败
     */
    bool execute();

    /**
     * @brief 兼容旧入口：创建并显示 Interface 窗口
     * @return 固定返回 0
     */
    int run();

    /**
     * @brief 获取碰撞结果列表
     * @return 结果常量引用
     */
    const std::vector<CollisionResult>& results() const { return m_results; }

    /**
     * @brief 获取最后一次错误信息
     * @return 错误描述字符串
     */
    QString lastError() const { return m_lastError; }

    /**
     * @brief 设置 DLL 路径
     * @param path DLL 文件路径
     */
    void setDllPath(const QString& path) { m_dllPath = path; }

private:
    bool initSDK();
    int findGerberLayer(QString& outLayerName);
    bool extractGraphics(int layerId, std::vector<GraphicInfo>& graphics);
    bool detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results);
    double calcShapeCounterArea(void* shapeCounter);
    bool addOverlapShapesToLayer(const std::vector<CollisionResult>& results, int layerId);
    bool checkLayerExists(const QString& layerName);
    void clearResults(std::vector<CollisionResult>& results);
    void clearShapeCounterShapes(void* shapeCounter);

    vSDK m_vSDK;
    void* JOB_PTR = nullptr;
    void* PCB_PTR = nullptr;
    void* BOARD_PTR = nullptr;
    int m_gerberLayerId = -1;
    QString m_layerName;

    std::vector<CollisionResult> m_results;
    QString m_lastError;
    QString m_dllPath;
};

#endif // LOGIC_H
