#ifndef INTERFACE_H
#define INTERFACE_H

#include <QWidget>
#include <QTranslator>
#include <QStandardItemModel>

#include "logic.h"
#include "changestylethread.h"

namespace Ui {
class Interface;
}

/**
 * @brief 应用程序主界面类
 * @details 提供无框窗体的用户交互界面，支持多语言切换、动态换肤、
 *          结果表格展示以及通过回调函数与外部模块通信。
 *          生命周期：由 logic::run() 创建，用户点击关闭按钮或调用 close() 时销毁。
 * @note 窗体采用 Qt::WA_DeleteOnClose 属性，关闭时自动释放内存。
 */
class Interface : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param[in] parent 父窗体指针，默认为 nullptr
     * @param[in] dllpath DLL 文件路径，用于回调标识
     * @details 初始化 UI、加载系统样式与语言、连接信号槽、启动换肤线程并初始化结果表格。
     * @pre parent 若为有效 QWidget，需保证其生命周期覆盖本对象。
     * @post 界面完成初始化，各子控件及逻辑对象处于可用状态。
     */
    explicit Interface(QWidget* parent = nullptr, QString dllpath = "");

    /**
     * @brief 析构函数
     * @details 释放 UI 对象 ui。
     */
    ~Interface();

    /**
     * @brief 从 system.ini 读取当前使用的皮肤名称
     * @param[out] str 接收皮肤名称的字符串引用
     * @details 读取 QSettings 中 Skin/UseSkin 的值。
     */
    void GetSystemStyle(QString& str);

    /**
     * @brief 根据皮肤名称加载并应用 QSS 样式表
     * @param[in] str 皮肤标识字符串，如 "BlackGold"、"Deongaree"、"Pink"、"Plain"
     * @details 将对应资源文件中的 QSS 内容读取并调用 setStyleSheet() 应用。
     * @note 若 str 不匹配任何已知皮肤，则直接返回不做任何操作。
     */
    void ChangeStyleSheet(QString str);

    /**
     * @brief 响应语言变更事件，加载对应翻译文件
     * @details 读取 system.ini 中的 Language/UseLanguage，若与当前语言不同，
     *          则加载对应 .qm 翻译文件并安装到 QApplication。
     */
    void onLanguageChange();

    /**
     * @brief 构造翻译文件完整路径
     * @param[in] appDirPath 应用程序所在目录路径
     * @param[in] moudleName 模块名称，用于拼接 .qm 文件名
     * @return 翻译文件的绝对路径
     * @details 根据 languages.ini 中的映射关系，将语言名称转换为文件后缀。
     */
    QString LanguageFilePath(QString appDirPath, QString moudleName);

    /**
     * @brief 获取当前配置的语言名称
     * @param[in] appDirPath 应用程序所在目录路径
     * @return 当前使用的语言字符串
     * @details 读取 System.ini 中 Language/UseLanguage 的值。
     */
    QString getCurrentLanguage(QString appDirPath);

    /**
     * @brief 设置外部回调函数指针
     * @param[in] callbackPointer 函数指针，类型为 void (*)(QString, int)
     * @details 保存指针到 m_pPoniter，供 RunCallbackFunction 调用。
     */
    void SetCallbackPointer(void* callbackPointer) { m_pPoniter = callbackPointer; }

    /**
     * @brief 执行外部回调函数，通知宿主程序当前状态
     * @param[in] dllpath DLL 路径参数（当前实现中未使用，仅保留接口一致性）
     * @param[in] status 状态码，0 表示关闭
     * @details 将 m_strDllPath 与 status 传递给已注册的回调函数。
     * @pre SetCallbackPointer 必须先被调用并传入有效函数指针，否则直接返回。
     * @note 内部使用 C 风格函数指针转换调用。
     */
    void RunCallbackFunction(QString dllpath, int status)
    {
        Q_UNUSED(dllpath)
        if (!m_pPoniter) return;
        void (*func)(QString, int) = (void (*)(QString, int)) m_pPoniter;
        func(m_strDllPath, status);
    }

    /** @brief 外部回调函数指针，用于向宿主程序报告状态 */
    void* m_pPoniter = nullptr;
    /** @brief 当前模块 DLL 路径，作为回调时的标识参数 */
    QString m_strDllPath;
    /** @brief 当前已加载的语言标识，用于避免重复加载 */
    QString m_strLan;
    /** @brief Qt 翻译器指针，负责加载 .qm 文件 */
    QTranslator* g_translator = nullptr;

protected:
    /**
     * @brief 鼠标按下事件，实现窗体拖动
     * @param[in] e 鼠标事件对象
     * @details 仅在 TitleDecoration_W 区域内且为左键时记录拖动偏移量。
     */
    void mousePressEvent(QMouseEvent* e);

    /**
     * @brief 鼠标移动事件，实现窗体拖动
     * @param[in] e 鼠标事件对象
     * @details 在 isPressedWidget 为 true 时，根据全局鼠标位置与偏移量移动窗体。
     */
    void mouseMoveEvent(QMouseEvent* e);

    /**
     * @brief 鼠标释放事件，结束拖动状态
     * @param[in] e 鼠标事件对象
     */
    void mouseReleaseEvent(QMouseEvent* e);

    /**
     * @brief Qt 变更事件处理
     * @param[in] e 事件对象
     * @details 捕获 QEvent::LanguageChange 以触发界面语言重翻译。
     */
    void changeEvent(QEvent* e);

    /**
     * @brief 关闭事件处理
     * @param[in] e 关闭事件对象
     * @details 将当前窗体位置 (PosX, PosY) 保存到 InterfaceLocation.ini。
     */
    void closeEvent(QCloseEvent* e);

private slots:
    /**
     * @brief 槽函数：修改当前皮肤
     * @param[in] str 新皮肤标识字符串
     * @details 由 ChangeStyleThread 的 ModifySkin 信号触发，调用 ChangeStyleSheet 更新样式。
     */
    void ModifyCurentSkin(QString str);

    /** @brief 槽函数：关闭按钮点击响应，执行回调并关闭窗体 */
    void CloseButton();

    /** @brief 槽函数：运行按钮点击响应，调用逻辑执行并刷新结果表格 */
    void OnRunButtonClicked();

    /** @brief 槽函数：表格行点击响应，跳转视角到违规对象(取 ObjectID 较小者坐标) */
    void OnResultTableRowClicked(const QModelIndex& index);

private:
    Ui::Interface* ui;                  /**< @brief UI 设计器生成的界面指针 */
    logic* m_logic;                  /**< @brief 业务逻辑处理对象 */

    QPoint MoveP;                       /**< @brief 鼠标按下时记录的全局位置偏移量，用于拖动窗体 */
    bool isPressedWidget = false;       /**< @brief 标记当前是否处于拖动按下状态 */

    QString usedSkin;                   /**< @brief 当前使用的皮肤名称 */
    ChangeStyleThread* thre;            /**< @brief 动态换肤后台线程指针 */

    QStandardItemModel* m_resultModel = nullptr; /**< @brief 结果表格数据模型 */

    /**
     * @brief 初始化结果展示表格
     * @details 创建 7 列标准数据模型，配置表头、样式、滚动条及选择行为。
     */
    void initResultTable();

    /**
     * @brief 更新结果表格显示内容
     * @details 将 logic 中的碰撞检测结果同步到 m_resultModel，
     *          动态增删行以匹配结果数量，并更新 TotalLabel。
     */
    void updateResultDisplay();

    /**
     * @brief 根据当前皮肤主题更新 Run 按钮样式
     * @details 读取 usedSkin，动态切换按钮背景图（big_button.png / big_button_disable.png）
     *          及文字颜色，保证与各主题 QSS 风格一致。
     */
    void updateRunButtonStyle();
};

#endif // INTERFACE_H
