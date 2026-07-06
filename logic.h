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
 * @details 描述 TOP 层中单条 Line 对象的几何属性、网络归属及其外扩 ShapeConter 句柄。
 */
struct LineInfo {
    int objectId = -1;           ///< 对象 ID（1-based）
    int netId = 0;               ///< 所属网络 ID
    double startX = 0.0, startY = 0.0;  ///< 起点坐标
    double endX = 0.0, endY = 0.0;      ///< 终点坐标
    double width = 0.0;          ///< 线宽
    double centerX = 0.0, centerY = 0.0;  ///< 中心坐标
    double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;  ///< 外扩后的包围盒
    void* shapeCounter = nullptr;  ///< 外扩 0.1mm 后的 ShapeConter 句柄
};

/**
 * @brief 违规检测结果结构体
 * @details 描述一对跨网络 Line 对象检测到的短路或间距违规信息。
 */
struct CollisionResult {
    int index = 0;              ///< 违规序号（1-based）
    QString layerName;          ///< 所属层名
    int objectId1 = -1;         ///< 对象 1 的 ID
    int netId1 = 0;             ///< 对象 1 的网络 ID
    QString position1;          ///< 对象 1 的中心坐标字符串
    double centerX1 = 0.0, centerY1 = 0.0;  ///< 对象 1 的中心坐标
    int objectId2 = -1;         ///< 对象 2 的 ID
    int netId2 = 0;             ///< 对象 2 的网络 ID
    QString position2;          ///< 对象 2 的中心坐标字符串
    double centerX2 = 0.0, centerY2 = 0.0;  ///< 对象 2 的中心坐标
    double distance = 0.0;      ///< 两对象最小间距（短路时可能为负）
    int violationType = 0;       ///< 违规类型：1=短路，2=间距违规
};

/**
 * @brief 核心业务逻辑类
 * @details 负责跨网络间距与短路违规检测：初始化 vSDK、提取 TOP 层线段图形、
 *          按 netId 分组后两两检测相交与最小距离，输出违规结果并附加外扩轮廓显示。
 */
class logic : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param[in] parent 父窗体指针
     */
    explicit logic(QWidget* parent = nullptr);

    /**
     * @brief 析构函数，释放保留的外扩 ShapeConter 句柄并清理结果
     */
    ~logic();

    /**
     * @brief 执行完整的违规检测流程
     * @return 成功返回 true；失败返回 false 并设置 lastError
     */
    bool execute();

    /**
     * @brief 创建并显示主界面
     * @return 固定返回 0
     */
    int run();

    /**
     * @brief 跳转定位到指定违规检测结果
     * @param[in] resultIndex m_results 中的下标（0-based）
     * @return 成功返回 true；越界返回 false
     * @details 高亮违规双方对象并跳转视角到 ObjectID 较小者的中心坐标。
     */
    bool jumpToViolation(int resultIndex);

    /** @brief 获取违规结果列表（只读） */
    const std::vector<CollisionResult>& results() const { return m_results; }

    /** @brief 获取最近一次错误描述 */
    QString lastError() const { return m_lastError; }

private:
    void* JOB_PTR = nullptr;    ///< 当前 Job 句柄
    void* PCB_PTR = nullptr;    ///< 当前 PCB 句柄
    void* BOARD_PTR = nullptr;  ///< 当前 Board 句柄
    vSDK m_vSDK;               ///< vSDK 封装对象

    QString m_dllPath;          ///< DLL 路径
    int m_layerId = -1;         ///< 目标层 ID（TOP 层）
    QString m_layerName;        ///< 目标层名
    std::vector<CollisionResult> m_results;  ///< 违规检测结果集
    QString m_lastError;        ///< 最近一次错误描述
    /// 已加入层显示的外扩 ShapeConter 句柄，须保持存活（SDK 不深拷贝 shape），
    /// 直到下一次 execute 或析构时才清理。
    std::vector<void*> m_outlineShapeConters;

    /**
     * @brief 初始化 vSDK 并获取 Job/PCB/Board 句柄
     * @return 成功返回 true
     */
    bool initSDK();

    /**
     * @brief 查找 TOP 层 ID（层名含 "TOP"、层类型为 ltELECTRICAL、层侧面为 lsTOP）
     * @return 找到返回层 ID；未找到返回 -1
     */
    int findTopLayerId();

    /**
     * @brief 从指定层提取所有 Line 几何并生成外扩 ShapeConter
     * @param[in] layerId 目标层 ID
     * @param[out] lines 输出的线段信息列表
     * @return 成功返回 true
     */
    bool extractLines(int layerId, std::vector<LineInfo>& lines);

    /**
     * @brief 跨网络违规检测
     * @param[in] lines 线段信息列表
     * @param[out] results 输出的违规结果集
     * @return 成功返回 true
     */
    bool detectViolations(const std::vector<LineInfo>& lines, std::vector<CollisionResult>& results);

    /**
     * @brief 释放 lines 中残留的 ShapeConter 句柄
     * @param[in,out] lines 线段信息列表，调用后 shapeCounter 置空
     */
    void clearShapeResources(std::vector<LineInfo>& lines);

    /** @brief 清空违规结果集 */
    void clearResults();

    static int s_layerObjectCount;  ///< 当前层对象总数（调试用）
};

#endif // LOGIC_H
