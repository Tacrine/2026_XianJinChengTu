#ifndef INTERFACE_H
#define INTERFACE_H

#include <QWidget>
#include <QTranslator>
#include <QStandardItemModel>
#include <QMessageBox>
#include <QHeaderView>

#include "logic.h"
#include "changestylethread.h"

namespace Ui {
class Interface;
}

/**
 * @brief 插件主界面类
 * @details 提供无标题栏窗口、换肤、多语言、结果表格展示等功能
 */
class Interface : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     * @param dllpath DLL 路径
     */
    explicit Interface(QWidget* parent = nullptr, QString dllpath = "");

    /**
     * @brief 析构函数
     */
    ~Interface();

    // Style
    /**
     * @brief 从 system.ini 读取当前使用的皮肤名称
     * @param str 输出皮肤名称
     */
    void GetSystemStyle(QString& str);

    /**
     * @brief 根据皮肤名称加载并应用 QSS 样式表
     * @param str 皮肤名称
     */
    void ChangeStyleSheet(QString str);

    // Language
    /**
     * @brief 根据 system.ini 语言配置加载翻译文件
     */
    void onLanguageChange();

    /**
     * @brief 获取翻译文件完整路径
     * @param appDirPath 应用目录
     * @param moudleName 模块名
     * @return .qm 翻译文件路径
     */
    QString LanguageFilePath(QString appDirPath, QString moudleName);

    /**
     * @brief 获取当前使用的语言代码
     * @param appDirPath 应用目录
     * @return 语言代码字符串
     */
    QString getCurrentLanguage(QString appDirPath);

    /**
     * @brief 设置回调函数指针
     * @param callbackPointer 函数指针
     */
    void SetCallbackPointer(void* callbackPointer)
    {
        m_pPoniter = callbackPointer;
    }

    /**
     * @brief 执行回调函数通知宿主程序
     * @param dllpath DLL 路径
     * @param status 状态码
     */
    void RunCallbackFunction(QString dllpath, int status)
    {
        if (!m_pPoniter) return;
        void (*Funcc)(QString, int);
        Funcc = (void (*)(QString, int)) m_pPoniter;
        Funcc(dllpath, status);
    }

    void* m_pPoniter = nullptr;                 /**< 回调函数指针 */
    typedef void (*Funcc)(QString dllpath, int status); /**< 回调函数类型定义 */
    QString m_strDllPath;                       /**< DLL 路径 */

    // Translate
    QString m_strLan;                           /**< 当前语言代码 */
    QTranslator* g_translator = nullptr;        /**< 翻译器指针 */

protected:
    /**
     * @brief 鼠标按下事件：记录拖动起点
     * @param e 鼠标事件
     */
    void mousePressEvent(QMouseEvent* e);

    /**
     * @brief 鼠标移动事件：实现窗口拖动
     * @param e 鼠标事件
     */
    void mouseMoveEvent(QMouseEvent* e);

    /**
     * @brief 鼠标释放事件：结束拖动
     * @param e 鼠标事件
     */
    void mouseReleaseEvent(QMouseEvent* e);

    /**
     * @brief 系统事件处理（语言变更等）
     * @param e 事件
     */
    void changeEvent(QEvent* e);

    /**
     * @brief 窗口关闭事件：保存窗口位置
     * @param e 关闭事件
     */
    void closeEvent(QCloseEvent* e);

private slots:
    /**
     * @brief 换肤线程通知槽函数
     * @param str 新皮肤名称
     */
    void ModifyCurentSkin(QString str);

    /**
     * @brief 关闭按钮槽函数
     */
    void CloseButton();

    /**
     * @brief Run 按钮槽函数：执行检测并刷新结果
     */
    void OnRunButtonClicked();

private:
    Ui::Interface* ui;
    logic logic;

    // 窗口移动相关
    QPoint MoveP;               /**< 窗口拖动偏移量 */
    bool isPressedWidget = false; /**< 标题栏是否按下 */

    // 换肤相关
    QString usedSkin;           /**< 当前使用的皮肤 */
    ChangeStyleThread* thre;    /**< 换肤监控线程 */

    // 结果表格
    QStandardItemModel* m_resultModel = nullptr; /**< 结果数据模型 */

    /**
     * @brief 初始化结果表格样式与列头
     */
    void initResultTable();

    /**
     * @brief 将 logic 检测结果刷新到表格
     */
    void updateResultDisplay();
};

#endif // INTERFACE_H
