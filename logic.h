#ifndef LOGIC_H
#define LOGIC_H

#include "vSDK.h"
#include <QObject>
#include <QString>
#include <vector>

/**
 * @brief 图形信息结构体
 * @details 描述从 Gerber 层中提取的单个图形对象的几何属性，
 *          支持圆形（shapeType=1）与矩形（shapeType=2）两种基本类型。
 */
struct GraphicInfo {
    int objectId = -1;      /**< @brief 对象在层中的索引 ID（从 1 开始） */
    int shapeType = 0;      /**< @brief 图形类型：1=圆形，2=矩形，0=其他 */
    double centerX = 0.0, centerY = 0.0; /**< @brief 图形中心坐标 */
    double diameter = 0.0;  /**< @brief 圆形直径（仅圆形有效） */
    double length = 0.0, width = 0.0;    /**< @brief 矩形长宽（仅矩形有效） */
    double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0; /**< @brief 图形包围盒坐标 */
    double area = 0.0;      /**< @brief 图形面积，单位与坐标系一致 */
};

/**
 * @brief 碰撞检测结果结构体
 * @details 记录两个图形对象之间的空间重叠关系，包括相交面积占比及交叠形状句柄。
 */
struct CollisionResult {
    int index = 0;                  /**< @brief 结果序号（从 1 开始） */
    QString layerName;              /**< @brief 发生碰撞的层名称 */
    int objectId1 = -1;             /**< @brief 第一个图形对象的 ID */
    QString position1;              /**< @brief 第一个图形对象的中心位置字符串，如 "(x,y)" */
    int objectId2 = -1;             /**< @brief 第二个图形对象的 ID */
    QString position2;              /**< @brief 第二个图形对象的中心位置字符串，如 "(x,y)" */
    double coverage = 0.0;          /**< @brief 相交面积占并集面积的百分比 */
    void* intersectShapeCounter = nullptr; /**< @brief 交叠形状的 ShapeCounter 句柄，供后续写入 CustomLayer */
};

/**
 * @brief 核心业务逻辑类
 * @details 负责初始化 vSDK、从当前 PCB 工程中查找目标 Gerber 层、
 *          提取圆形/矩形图形、检测图形间碰撞、计算覆盖比例，
 *          并将碰撞交叠形状写入新的 CustomLayer。
 * @note 该类继承 QObject，支持 Qt 对象树内存管理。
 */
class logic : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param[in] parent 父对象指针，默认为 nullptr
     * @details 仅初始化基类 QObject，不涉及 vSDK 操作。
     */
    explicit logic(QWidget* parent = nullptr);

    /**
     * @brief 析构函数
     * @details 调用 clearResults 释放所有 CollisionResult 中持有的 ShapeCounter 资源。
     */
    ~logic();

    /**
     * @brief 执行业务主流程
     * @return true 表示执行成功，false 表示失败
     * @details 依次完成：初始化 SDK、检查 CustomLayer 是否存在、查找 SPT.gbr 层、
     *          提取图形、检测碰撞、创建 CustomLayer 并写入交叠形状。
     * @retval true 所有步骤成功完成，结果已保存到 m_results
     * @retval false 某步骤失败，错误信息可通过 lastError() 获取
     * @note 若 CustomLayer 已存在或 SPT.gbr 层未找到，将提前返回失败。
     */
    bool execute();

    /**
     * @brief 启动并显示界面
     * @return 固定返回 0
     * @details 创建 Interface 窗体对象，设置 WA_DeleteOnClose 并显示。
     */
    int run();

    /**
     * @brief 获取碰撞检测结果列表
     * @return 常量引用，指向内部存储的 CollisionResult 向量
     * @details 仅在 execute() 成功返回后，结果才有效。
     */
    const std::vector<CollisionResult>& results() const { return m_results; }

    /**
     * @brief 获取最近一次错误描述
     * @return 错误信息字符串
     * @details 当 execute() 返回 false 时，可通过本方法读取具体失败原因。
     */
    QString lastError() const { return m_lastError; }

    /**
     * @brief 设置 DLL 路径
     * @param[in] path DLL 文件路径
     * @details 保存路径到 m_dllPath，供 run() 创建界面时传递。
     */
    void setDllPath(const QString& path) { m_dllPath = path; }

private:
    /**
     * @brief 初始化 vSDK 并获取当前工程指针
     * @return true 初始化成功，false 失败
     * @details 依次调用 vSDK_Init、vSDK_GetCurrentJob、vSDK_Job_GetCurrentPcb、vSDK_Pcb_GetBoard。
     * @retval true JOB_PTR、PCB_PTR、BOARD_PTR 均已成功获取
     * @retval false 任一步骤返回非 1，m_lastError 被置为对应错误信息
     */
    bool initSDK();

    /**
     * @brief 在当前 PCB 中查找包含 "SPT" 的 Gerber 层
     * @param[out] outLayerName 若找到，接收该层的名称（取 QFileInfo::fileName）
     * @return 层 ID（大于 0），未找到返回 -1
     * @details 遍历所有层，通过 vSDK_Layer_GetLayerName 获取名称并进行大小写不敏感匹配。
     */
    int findGerberLayer(QString& outLayerName);

    /**
     * @brief 从指定层提取所有 Circle 和 Rectangle 图形信息
     * @param[in] layerId 目标层 ID
     * @param[out] graphics 输出参数，接收提取后的 GraphicInfo 列表
     * @return true 提取成功（即使图形为空也返回 true），false 表示 SDK 调用失败
     * @details 遍历层内所有对象，通过 vSDK 获取形状类型及几何数据。
     *          若直接获取 shape 失败，会尝试通过 ShapeCounter 间接获取。
     * @note 对于不支持的形状类型，仅记录包围盒与面积，shapeType 置为 0。
     */
    bool extractGraphics(int layerId, std::vector<GraphicInfo>& graphics);

    /**
     * @brief 检测图形之间的碰撞并计算覆盖比例
     * @param[in] graphics 从目标层提取的图形信息列表
     * @param[out] results 输出参数，接收所有碰撞结果
     * @return true 检测完成，false 表示严重错误（当前实现恒返回 true）
     * @details 核心算法：
     *          1. 将所有对象按奇偶分别加入两个 ShapeCounter（sc1/sc2）。
     *          2. 调用 vSDK_ShapeConter_GetTouch 获取所有空间接触对。
     *          3. 对每个接触对，排除自碰撞和重复对。
     *          4. 通过 gidMap 索引到 GraphicInfo，计算相交面积与并集面积比例。
     *          5. 若 intersectArea > 1e-12，保留交叠 ShapeCounter 供后续写入 CustomLayer。
     * @note processedPairs 用于保证同一对对象只输出一次结果。
     */
    bool detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results);

    /**
     * @brief 计算 ShapeCounter 中所有形状的面积总和
     * @param[in] shapeCounter 形状计数器句柄
     * @return 总面积，若 shapeCounter 为空则返回 0.0
     * @details 遍历 ShapeCounter 内每个 shape，累加 vSDK_Shape_GetShapeArea 结果，
     *          并负责销毁临时创建的 shape 对象。
     */
    double calcShapeCounterArea(void* shapeCounter);

    /**
     * @brief 检查指定名称的层是否已存在于当前 Board 中
     * @param[in] layerName 待检查的层名称
     * @return true 层已存在，false 层不存在或查询失败
     * @details 遍历 Board 内所有层，逐层比对 vSDK_Layer_GetLayerName 返回的 UTF-8 名称。
     */
    bool checkLayerExists(const QString& layerName);

    /**
     * @brief 清空结果向量并释放其中持有的 ShapeCounter 资源
     * @param[in,out] results 碰撞结果向量
     * @details 对每个结果的 intersectShapeCounter 调用 clearShapeCounterShapes 和 vSDK_Delete_ShapeConter，
     *          最后清空向量。
     */
    void clearResults(std::vector<CollisionResult>& results);

    /**
     * @brief 清空 ShapeCounter 内所有 shape 并销毁
     * @param[in] shapeCounter 形状计数器句柄
     * @details 遍历 ShapeCounter，对每个 shape 调用 vSDK_Shape_DestroyShape。
     * @note 本方法仅销毁 shape，不释放 ShapeCounter 本身。
     */
    void clearShapeCounterShapes(void* shapeCounter);

    vSDK m_vSDK;                    /**< @brief vSDK 实例，封装所有底层 PCB 数据访问接口 */
    void* JOB_PTR = nullptr;        /**< @brief 当前作业（Job）句柄，由 initSDK 获取 */
    void* PCB_PTR = nullptr;        /**< @brief 当前 PCB 句柄，由 initSDK 获取 */
    void* BOARD_PTR = nullptr;      /**< @brief 当前 Board 句柄，由 initSDK 获取 */
    int m_gerberLayerId = -1;       /**< @brief 查找到的 SPT 层 ID，execute 成功后有效 */
    QString m_layerName;            /**< @brief 查找到的 SPT 层名称 */

    std::vector<CollisionResult> m_results; /**< @brief 最后一次 execute 的碰撞检测结果 */
    QString m_lastError;            /**< @brief 最近一次错误描述 */
    QString m_dllPath;              /**< @brief 模块 DLL 路径 */
};

#endif // LOGIC_H
