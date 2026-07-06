#include "interface.h"
#include "ui_interface.h"
#include <QMouseEvent>
#include <QSettings>
#include <QTextCodec>
#include <QScrollBar>
#include <QMessageBox>
#include <QHeaderView>
#include <QFile>
#include <QDebug>

/**
 * @brief 构造函数
 * @param[in] parent 父窗体指针
 * @param[in] dllPath DLL 路径，用于回调标识
 * @details 完成以下初始化步骤：
 *          1. 调用 setupUi 构建界面；
 *          2. 设置无框窗体标志、样式背景属性及关闭自动删除属性；
 *          3. 读取系统皮肤并应用对应 QSS；
 *          4. 创建 ChangeStyleThread 并连接信号槽，启动后台线程监听皮肤变更；
 *          5. 绑定关闭按钮、运行按钮及表格行的点击事件；
 *          6. 创建业务逻辑对象 logic；
 *          7. 根据当前皮肤更新 Run 按钮样式；
 *          8. 初始化结果表格并加载当前语言。
 */
Interface::Interface(QWidget* parent, QString dllPath)
    : QWidget(parent)
    , m_strDllPath(dllPath)
    , ui(new Ui::Interface)
{
    ui->setupUi(this);
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_StyledBackground);
    setAttribute(Qt::WA_DeleteOnClose);

    GetSystemStyle(usedSkin);
    ChangeStyleSheet(usedSkin);

    thre = new ChangeStyleThread(usedSkin);
    connect(thre, SIGNAL(finished()), thre, SLOT(quit()));
    connect(thre, SIGNAL(finished()), thre, SLOT(deleteLater()));
    connect(thre, SIGNAL(ModifySkin(QString)), this, SLOT(ModifyCurentSkin(QString)));
    thre->start();

    connect(ui->Close, &QToolButton::clicked, this, &Interface::CloseButton);
    connect(ui->Run, &QPushButton::clicked, this, &Interface::OnRunButtonClicked);
    connect(ui->tableView, &QTableView::clicked, this, &Interface::OnResultTableRowClicked);

    m_logic = new logic(this);

    updateRunButtonStyle();

    initResultTable();
    onLanguageChange();
}

/**
 * @brief 析构函数
 * @details 释放 new Ui::Interface 创建的 UI 对象及业务逻辑对象 m_logic。
 */
Interface::~Interface()
{
    delete m_logic;
    delete ui;
}

/**
 * @brief 读取系统皮肤配置
 * @param[out] str 接收皮肤名称的字符串引用
 * @details 读取 applicationDirPath/system.ini 中 Skin 分组下 UseSkin 的值，
 *          设置编码为 UTF-8。
 */
void Interface::GetSystemStyle(QString& str)
{
    QSettings settings(QCoreApplication::applicationDirPath() + "/system.ini", QSettings::IniFormat);
    settings.setIniCodec(QTextCodec::codecForName("UTF_8"));
    settings.beginGroup("Skin");
    str = settings.value("UseSkin").toString();
    settings.endGroup();
}

/**
 * @brief 根据皮肤名称加载并应用 QSS 样式表
 * @param[in] str 皮肤标识字符串，如 "BlackGold"、"Deongaree"、"Pink"、"Plain"
 * @details 根据 str 选择对应的资源文件路径（Gold_SE.txt、Blue_SE.txt、Pink_SE.txt、White_SE.txt），
 *          读取文件内容后通过 setStyleSheet 应用到当前窗体。
 * @note 若 str 不匹配任何已知皮肤，则直接返回不做任何操作。
 */
void Interface::ChangeStyleSheet(QString str)
{
    QString qssPath;
    if (str == "BlackGold")
        qssPath = ":/new/prefix1/QSS/Gold_SE.txt";
    else if (str == "Deongaree")
        qssPath = ":/new/prefix1/QSS/Blue_SE.txt";
    else if (str == "Pink")
        qssPath = ":/new/prefix1/QSS/Pink_SE.txt";
    else if (str == "Plain")
        qssPath = ":/new/prefix1/QSS/White_SE.txt";
    else
        return;

    QFile f(qssPath);
    if (f.open(QFile::ReadOnly | QFile::Text))
        setStyleSheet(QString::fromLatin1(f.readAll()));
}

/**
 * @brief 响应语言变更事件，加载对应翻译文件
 * @details 读取 system.ini 中 Language/UseLanguage 的值并与 m_strLan 比较，
 *          若不同则通过 LanguageFilePath 获取 .qm 文件路径，
 *          创建或复用 QTranslator 加载翻译并安装到 QApplication，
 *          最后更新 m_strLan。
 * @note 若语言未发生变化，则直接返回，避免重复加载。
 */
void Interface::onLanguageChange()
{
    QSettings s(QCoreApplication::applicationDirPath() + "/system.ini", QSettings::IniFormat);
    s.setIniCodec(QTextCodec::codecForName("UTF_8"));
    s.beginGroup("Language");
    QString lan = s.value("UseLanguage").toString();
    s.endGroup();
    if (m_strLan == lan)
        return;

    QString qm = LanguageFilePath(qApp->applicationDirPath(), "emptyExampleWithUI");
    if (QFile(qm).exists()) {
        if (!g_translator)
            g_translator = new QTranslator();
        g_translator->load(qm);
        qApp->installTranslator(g_translator);
    }
    m_strLan = lan;
}

/**
 * @brief 构造翻译文件完整路径
 * @param[in] appDirPath 应用程序所在目录路径
 * @param[in] moudleName 模块名称，用于拼接 .qm 文件名
 * @return 翻译文件的绝对路径
 * @details 调用 getCurrentLanguage 获取当前语言，再读取 Language/languages.ini
 *          中 LanguageName 分组下的映射值 flag，最终返回
 *          appDirPath/Language/moudleName_flag.qm。
 */
QString Interface::LanguageFilePath(QString appDirPath, QString moudleName)
{
    QString language = getCurrentLanguage(appDirPath);
    QSettings ini(appDirPath + "/Language/languages.ini", QSettings::IniFormat);
    QString flag = ini.value("LanguageName/" + language).toString();
    return appDirPath + "/Language/" + moudleName + "_" + flag + ".qm";
}

/**
 * @brief 获取当前配置的语言名称
 * @param[in] appDirPath 应用程序所在目录路径
 * @return 当前使用的语言字符串
 * @details 读取 appDirPath/System.ini 中 Language/UseLanguage 的值。
 */
QString Interface::getCurrentLanguage(QString appDirPath)
{
    QSettings ini(appDirPath + "/System.ini", QSettings::IniFormat);
    return ini.value("Language/UseLanguage").toString();
}

/**
 * @brief 鼠标按下事件，实现窗体拖动
 * @param[in] e 鼠标事件对象
 * @details 判断鼠标位置是否在 TitleDecoration_W 区域内且为左键按下，
 *          若是则将 isPressedWidget 置为 true，并记录全局位置与窗体左上角的偏移量 MoveP。
 */
void Interface::mousePressEvent(QMouseEvent* e)
{
    QRect r = ui->TitleDecoration_W->geometry();
    if (r.contains(e->pos()) && e->buttons() == Qt::LeftButton) {
        isPressedWidget = true;
        MoveP = e->globalPos() - frameGeometry().topLeft();
        e->accept();
    }
}

/**
 * @brief 鼠标移动事件，实现窗体拖动
 * @param[in] e 鼠标事件对象
 * @details 在 isPressedWidget 为 true 且左键持续按下时，
 *          根据 e->globalPos() - MoveP 计算新位置，并通过 move() 移动窗体。
 */
void Interface::mouseMoveEvent(QMouseEvent* e)
{
    if (isPressedWidget && e->buttons() == Qt::LeftButton) {
        move(e->globalPos() - MoveP);
        e->accept();
    }
}

/**
 * @brief 鼠标释放事件，结束拖动状态
 * @param[in] e 鼠标事件对象
 * @details 将 isPressedWidget 置为 false，结束拖动状态。
 */
void Interface::mouseReleaseEvent(QMouseEvent* e)
{
    Q_UNUSED(e);
    isPressedWidget = false;
}

/**
 * @brief Qt 变更事件处理
 * @param[in] e 事件对象
 * @details 仅处理 QEvent::LanguageChange：调用 onLanguageChange() 加载翻译文件，
 *          并调用 ui->retranslateUi(this) 刷新界面文本。
 */
void Interface::changeEvent(QEvent* e)
{
    switch (e->type()) {
    case QEvent::LanguageChange:
        onLanguageChange();
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

/**
 * @brief 关闭事件处理
 * @param[in] e 关闭事件对象
 * @details 将当前窗体的 X、Y 坐标写入 InterfaceLocation.ini 中
 *          emptyExampleWithUI/PosX 与 PosY，供下次启动时恢复位置。
 */
void Interface::closeEvent(QCloseEvent* e)
{
    Q_UNUSED(e);
    QSettings ini(QString("%1\\Tools\\ExampleProgram/InterfaceLocation.ini")
                      .arg(QCoreApplication::applicationDirPath()),
                  QSettings::IniFormat);
    ini.setValue("emptyExampleWithUI/PosX", pos().x());
    ini.setValue("emptyExampleWithUI/PosY", pos().y());
}

/**
 * @brief 修改当前皮肤（槽函数）
 * @param[in] str 新皮肤标识字符串
 * @details 更新 usedSkin 变量，调用 ChangeStyleSheet 应用新皮肤样式，
 *          并调用 updateRunButtonStyle 同步更新 Run 按钮外观。
 */
void Interface::ModifyCurentSkin(QString str)
{
    usedSkin = str;
    ChangeStyleSheet(str);
    updateRunButtonStyle();
}

/**
 * @brief 关闭按钮槽函数
 * @details 先调用 RunCallbackFunction(m_strDllPath, 0) 通知宿主程序关闭状态，
 *          再调用 close() 关闭窗体。
 */
void Interface::CloseButton()
{
    RunCallbackFunction(m_strDllPath, 0);
    close();
}

/**
 * @brief 运行按钮槽函数
 * @details 调用 logic->execute() 执行业务逻辑。
 *          若返回 false，弹出 QMessageBox::critical 显示错误信息；
 *          若成功，调用 updateResultDisplay() 刷新结果表格。
 */
void Interface::OnRunButtonClicked()
{
    if (!m_logic->execute()) {
        QMessageBox::critical(this, "Error", m_logic->lastError());
        return;
    }
    updateResultDisplay();
}

/**
 * @brief 表格行点击槽函数
 * @param[in] index 模型索引
 * @details 检查索引有效性，调用 logic->jumpToViolation(index.row()) 跳转到对应违规对象。
 *          若跳转失败，输出调试信息。
 */
void Interface::OnResultTableRowClicked(const QModelIndex& index)
{
    if (!index.isValid()) return;
    if (!m_logic->jumpToViolation(index.row())) {
        qDebug() << "jumpToViolation failed for row" << index.row();
    }
}

/**
 * @brief 初始化结果表格
 * @details 创建 QStandardItemModel，设置 6 列（Index, LayerName, ObjectID_1, Position_1,
 *          ObjectID_2, Position_2），绑定到 tableView。
 *          配置表头拉伸、整行选择、只读模式，并应用深色主题 QSS 样式。
 */
void Interface::initResultTable()
{
    m_resultModel = new QStandardItemModel(this);
    m_resultModel->setColumnCount(6);
    m_resultModel->setHorizontalHeaderLabels(QStringList()
        << "Index" << "LayerName" << "ObjectID_1" << "Position_1"
        << "ObjectID_2" << "Position_2");
    ui->tableView->setModel(m_resultModel);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->tableView->setStyleSheet(
        "QTableView { border: 1px solid #2c2c2d; background-color: #212123; "
        "gridline-color: #2c2c2d; outline: none; font: 12px; font-family: Segoe UI; "
        "color: #ECEAE6; selection-background-color: #353639; }"
        "QTableView::item { background-color: #212123; color: #ECEAE6; "
        "font: 12px; font-family: Segoe UI; }"
        "QTableView::item:selected { background-color: #353639; font: 12px; "
        "font-family: Segoe UI; color: #ECEAE6; }");

    ui->tableView->horizontalHeader()->setStyleSheet(
        "QHeaderView { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }"
        "QHeaderView::section { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; "
        "border: 1px solid #2c2c2d; }"
        "QHeaderView::section:checked { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }"
        "QHeaderView::section:!checked { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }");

    ui->tableView->verticalHeader()->setVisible(false);

    ui->tableView->verticalScrollBar()->setStyleSheet(
        "QScrollBar:vertical { border: 0px; background: #353639; width: 15px; margin: 20px 0px 20px 0px; }"
        "QScrollBar::handle:vertical { background: #47494C; min-height: 20px; border-radius: 2px; }"
        "QScrollBar::add-line:vertical { background: transparent; height: 0px; }"
        "QScrollBar::sub-line:vertical { background: transparent; height: 0px; }"
        "QScrollBar::add-page:vertical { background: #353639; }"
        "QScrollBar::sub-page:vertical { background: #353639; }");
}

/**
 * @brief 更新结果展示
 * @details 从 logic->results() 获取最新碰撞检测结果：
 *          1. 更新 TotalLabel 显示总记录数；
 *          2. 遍历结果，逐行逐列设置 QStandardItem 文本，
 *             若单元格 item 不存在则新建；
 *          3. 若旧行数大于新行数，删除多余行以保证表格与结果数量一致。
 */
void Interface::updateResultDisplay()
{
    const auto& results = m_logic->results();
    ui->TotalLabel->setText(QString("Total: %1").arg(results.size()));

    int newRowCount = static_cast<int>(results.size());
    int oldRowCount = m_resultModel->rowCount();

    for (int row = 0; row < newRowCount; ++row) {
        const auto& res = results[row];
        for (int col = 0; col < 6; ++col) {
            QStandardItem* item = m_resultModel->item(row, col);
            if (!item) {
                item = new QStandardItem();
                m_resultModel->setItem(row, col, item);
            }
            switch (col) {
            case 0: item->setText(QString::number(res.index)); break;
            case 1: item->setText(res.layerName); break;
            case 2: item->setText(QString::number(res.objectId1)); break;
            case 3: item->setText(res.position1); break;
            case 4: item->setText(QString::number(res.objectId2)); break;
            case 5: item->setText(res.position2); break;
            }
        }
    }

    if (oldRowCount > newRowCount)
        m_resultModel->removeRows(newRowCount, oldRowCount - newRowCount);
}

/**
 * @brief 根据当前皮肤主题更新 Run 按钮样式
 * @details 依据 usedSkin 的值切换按钮背景图路径和文字颜色：
 *          - BlackGold -> GoldIcon，深棕文字
 *          - Deongaree -> BlueIcon，白色文字
 *          - Pink      -> PinkIcon，白色文字
 *          - Plain     -> WhiteIcon，白色文字
 */
void Interface::updateRunButtonStyle()
{
    QString iconPath;
    QString normalColor;
    QString hoverColor;
    QString disabledColor;

    if (usedSkin == "BlackGold") {
        iconPath = "GoldIcon";
        normalColor = "#4E3413";
        hoverColor = "#835D2C";
        disabledColor = "rgba(78, 52, 19, 0.5)";
    } else if (usedSkin == "Deongaree") {
        iconPath = "BlueIcon";
        normalColor = "#FFFFFF";
        hoverColor = "#868c93";
        disabledColor = "rgba(255, 255, 255, 0.5)";
    } else if (usedSkin == "Pink") {
        iconPath = "PinkIcon";
        normalColor = "white";
        hoverColor = "#ffc4d9";
        disabledColor = "rgba(255, 255, 255, 0.5)";
    } else if (usedSkin == "Plain") {
        iconPath = "WhiteIcon";
        normalColor = "white";
        hoverColor = "#ADD2F9";
        disabledColor = "#ADD2F9";
    } else {
        return;
    }

    ui->Run->setStyleSheet(
        QString("QPushButton { font-family: Segoe UI; font-size: 13px; color: %1; "
                "border-image: url(:/new/prefix1/%2/big_button.png); }"
                "QPushButton:hover { color: %3; border-image: url(:/new/prefix1/%2/big_button.png); }"
                "QPushButton:pressed { color: %3; border-image: url(:/new/prefix1/%2/big_button.png); }"
                "QPushButton:disabled { color: %4; "
                "border-image: url(:/new/prefix1/%2/big_button_disable.png); }")
            .arg(normalColor, iconPath, hoverColor, disabledColor));
}