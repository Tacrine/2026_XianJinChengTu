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
 * @brief 构造函数实�?
 * @details 完�以下�始化步骤：
 *          1. 调用 setupUi 构建界��?
 *          2. 设置无框窗体标志�样�背景�关闭自动删除属性�?
 *          3. 读�系统皮肤并应用对�?QSS�?
 *          4. 创建 ChangeStyleThread 并连接信�槽，�动��线程监�皮肤�更�?
 *          5. 绑定关闭按钮与�行按钮的点击事件�?
 *          6. �置 Run 按钮的样�表�?
 *          7. �始化结果表格并加载当�语言�?
 * @param[in] parent 父窗体指�?
 * @param[in] dllPath DLL 路径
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
    // ??????????????
    connect(ui->tableView, &QTableView::clicked, this, &Interface::OnResultTableRowClicked);

    m_logic = new logic(this);

    updateRunButtonStyle();

    initResultTable();
    onLanguageChange();
}

/**
 * @brief �构函数实现
 * @details 释放�?new Ui::Interface 创建�?UI 对象�?
 */
Interface::~Interface()
{
    delete m_logic;
    delete ui;
}

/**
 * @brief 读�系统皮肤�置
 * @param[out] str 接收皮肤�称的字符串引用
 * @details 打开 applicationDirPath/system.ini，读�?Skin 分组�?UseSkin 键的值�?
 *          文件编�强制指定�?UTF-8�?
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
 * @brief 应用指定皮肤�?QSS 样��?
 * @param[in] str 皮肤标识字符�?
 * @details 根�皮肤�称映射到资�文件路径（Gold_SE.txt�Blue_SE.txt�Pink_SE.txt�White_SE.txt），
 *          读�文件全部内容并通过 setStyleSheet 应用到当�窗体�?
 * @note �?str �在预设列表中，函数直接返回，��任何�作�?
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
 * @brief 语言切�处�
 * @details 读� system.ini �?Language/UseLanguage 值，�?m_strLan 比对�?
 *          若��，则通过 LanguageFilePath 构�?.qm 文件路径，创�?加载 QTranslator 并安装到 QApplication�?
 *          �功加载�更�?m_strLan�?
 * @note 若翻译文件�存在，则�进行任何�作�?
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
 * @brief 构造翻译文件路�?
 * @param[in] appDirPath 应用程�目录
 * @param[in] moudleName 模��?
 * @return 翻译文件的�对路�?
 * @details 先调�?getCurrentLanguage 获�当�语言标识，�读� Language/languages.ini
 *          �?LanguageName 分组下对应语言�?flag 值，最终拼接为
 *          appDirPath/Language/moudleName_flag.qm�?
 */
QString Interface::LanguageFilePath(QString appDirPath, QString moudleName)
{
    QString language = getCurrentLanguage(appDirPath);
    QSettings ini(appDirPath + "/Language/languages.ini", QSettings::IniFormat);
    QString flag = ini.value("LanguageName/" + language).toString();
    return appDirPath + "/Language/" + moudleName + "_" + flag + ".qm";
}

/**
 * @brief 获�当�语言�置
 * @param[in] appDirPath 应用程�目录
 * @return 当�语言字符�?
 * @details 读� appDirPath/System.ini �?Language/UseLanguage 的值�?
 */
QString Interface::getCurrentLanguage(QString appDirPath)
{
    QSettings ini(appDirPath + "/System.ini", QSettings::IniFormat);
    return ini.value("Language/UseLanguage").toString();
}

/**
 * @brief 鼠标按下事件
 * @param[in] e 鼠标事件
 * @details 判断点击�置是��?TitleDecoration_W 控件几何范围内且为左键�?
 *          若满足�件，设置 isPressedWidget �?true，并计算全局�标与窗体左上角�移�?MoveP�?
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
 * @brief 鼠标移动事件
 * @param[in] e 鼠标事件
 * @details �?isPressedWidget �?true 且为左键拖动时，根� e->globalPos() - MoveP
 *          计算新�置并调用 move() 移动窗体�?
 */
void Interface::mouseMoveEvent(QMouseEvent* e)
{
    if (isPressedWidget && e->buttons() == Qt::LeftButton) {
        move(e->globalPos() - MoveP);
        e->accept();
    }
}

/**
 * @brief 鼠标释放事件
 * @param[in] e 鼠标事件
 * @details �?isPressedWidget �置�?false，结�拖动状��?
 */
void Interface::mouseReleaseEvent(QMouseEvent* e)
{
    Q_UNUSED(e);
    isPressedWidget = false;
}

/**
 * @brief Qt �更事件
 * @param[in] e 事件对象
 * @details 仅处�?QEvent::LanguageChange：调�?onLanguageChange() 加载翻译�?
 *          并调�?ui->retranslateUi(this) 刷新界�文本�?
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
 * @brief 关闭事件
 * @param[in] e 关闭事件
 * @details 将当�窗体的 X�Y �标写入 InterfaceLocation.ini �?
 *          emptyExampleWithUI/PosX �?PosY，供下次�动���置�?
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
 * @brief 修改当�皮肤（槽函数�?
 * @param[in] str 新皮肤��?
 * @details 直接调用 ChangeStyleSheet 应用新皮肤样��?
 */
void Interface::ModifyCurentSkin(QString str)
{
    usedSkin = str;
    ChangeStyleSheet(str);
    updateRunButtonStyle();
}

/**
 * @brief 关闭按钮槽函�?
 * @details 先调�?RunCallbackFunction(m_strDllPath, 0) 通知宿主程�关闭状�，
 *          �调�?close() 关闭窗体�?
 */
void Interface::CloseButton()
{
    RunCallbackFunction(m_strDllPath, 0);
    close();
}

/**
 * @brief �行按钮槽函�?
 * @details 调用 logic.execute() 执行业务逻辑�?
 *          若返�?false，弹�?QMessageBox::critical 显示错误信��?
 *          若�功，调用 updateResultDisplay() 刷新结果表格�?
 */
void Interface::OnRunButtonClicked()
{
    if (!m_logic->execute()) {
        QMessageBox::critical(this, "Error", m_logic->lastError());
        return;
    }
    updateResultDisplay();
}

void Interface::OnResultTableRowClicked(const QModelIndex& index)
{
    if (!index.isValid()) return;
    // index.row() ?? m_results ???(0-based)
    if (!m_logic->jumpToViolation(index.row())) {
        qDebug() << "Feat: jumpToViolation failed for row" << index.row();
    }
}

/**
 * @brief �始化结果表�?
 * @details 创建 QStandardItemModel，设�?7 列（Index, LayerName, ObjectID_1, Position_1,
 *          ObjectID_2, Position_2, Coverage），绑定�?tableView�?
 *          �置表头拉伸�整行选择��读模�，并应用深色主�?QSS 样��?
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
 * @details �?logic.results() 获�最新碰撞检测结果：
 *          1. 更新 TotalLabel 显示总记录数�?
 *          2. �历结果，�行�列设置 QStandardItem 文本�?
 *             若��元�?item �存在则新建�?
 *          3. �?6 列（Coverage）格�化为�留两��数的百分比字符串�?
 *          4. 若旧行数大于新行数，删除多余行以��表格与结果数�一致�?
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
 * @brief 根�当�皮肤主题更新 Run 按钮样�
 * @details �� usedSkin 的值切�按钮背景图路径和文字颜色：
 *          - BlackGold -> GoldIcon，深棕文�?
 *          - Deongaree -> BlueIcon，白色文�?
 *          - Pink      -> PinkIcon，白色文�?
 *          - Plain     -> WhiteIcon，白色文�?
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
