#include "interface.h"
#include "ui_interface.h"
#include <QMouseEvent>
#include <QSettings>
#include <QTextCodec>
#include <QScrollBar>

Interface::Interface(QWidget *parent, QString dllPath)
    : QWidget(parent)
    , m_strDllPath(dllPath)
    , ui(new Ui::Interface)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog); // 取消标题栏
    this->setAttribute(Qt::WA_StyledBackground);
    this->setAttribute(Qt::WA_DeleteOnClose); // modify by sq 20241111

    // 获取样式表
    GetSystemStyle(usedSkin);
    // 修改样式表
    ChangeStyleSheet(usedSkin);

    thre = new ChangeStyleThread(usedSkin);
    connect(thre,SIGNAL(finished()),thre,SLOT(quit()));
    connect(thre,SIGNAL(finished()),thre,SLOT(deleteLater()));
    connect(thre,SIGNAL(ModifySkin(QString)),this,SLOT(ModifyCurentSkin(QString)));
    thre->start();

    // 关联按钮的槽函数
    connect(ui->Close, &QToolButton::clicked, this, &Interface::CloseButton);
    connect(ui->Run, &QPushButton::clicked, this, &Interface::OnRunButtonClicked);

    // 设置 Run 按钮金色样式（使用 big_button.png 背景图）
    ui->Run->setStyleSheet(
        "QPushButton { font-family: Segoe UI; font-size: 13px; color: #4E3413; "
        "border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:hover { color: #835D2C; border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:pressed { color: #835D2C; border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:disabled { color: rgba(78, 52, 19, 0.5); "
        "border-image: url(:/new/prefix1/GoldIcon/big_button_disable.png); }");

    // 初始化logic
    logic.Init();

    // 初始化结果表格
    initResultTable();

    // 修改翻译
    onLanguageChange();
}

Interface::~Interface()
{
    delete ui;
}

void Interface::GetSystemStyle(QString &str)
{
    QString sIniFile = QCoreApplication::applicationDirPath() + QString("/system.ini");
    QSettings settings(sIniFile, QSettings::IniFormat);
    settings.setIniCodec(QTextCodec::codecForName("UTF_8"));
    settings.beginGroup("Skin");
    QString strSkin = settings.value("UseSkin").toString();
    settings.endGroup();
    str = strSkin;
}

void Interface::ChangeStyleSheet(QString str)
{
    QString qssPath;
    if(str == "BlackGold")
        qssPath = ":/new/prefix1/QSS/Gold_SE.txt";
    else if(str == "Deongaree")
        qssPath = ":/new/prefix1/QSS/Blue_SE.txt";
    else if(str == "Pink")
        qssPath = ":/new/prefix1/QSS/Pink_SE.txt";
    else if(str == "Plain")
        qssPath = ":/new/prefix1/QSS/White_SE.txt";
    else
        return;

    QFile sty(qssPath);
    if(sty.open(QFile::ReadOnly | QFile::Text))
    {
        QString stylesheet = QString::fromLatin1(sty.readAll());
        this->setStyleSheet(stylesheet);
    }
}

void Interface::onLanguageChange()
{
    QString sIniFile = QCoreApplication::applicationDirPath() + QString("/system.ini");
    QSettings settings(sIniFile, QSettings::IniFormat);
    settings.setIniCodec(QTextCodec::codecForName("UTF_8"));
    settings.beginGroup("Language");
    QString strLan = settings.value("UseLanguage").toString();
    settings.endGroup();
    if(m_strLan == strLan)
    {
        return;
    }
    QString lanStr = "emptyExampleWithUI";
    QString qmFile = LanguageFilePath(qApp->applicationDirPath(), lanStr);
    if(QFile(qmFile).exists())
    {
        if(g_translator == nullptr)
        {
            g_translator=new QTranslator();
        }
        g_translator->load(qmFile);
        qApp->installTranslator(g_translator);
    }
    m_strLan = strLan;
}

QString Interface::LanguageFilePath(QString appDirPath, QString moudleName)
{
    QString language = getCurrentLanguage(appDirPath);
    QString sLangIniFile = appDirPath + "/Language/languages.ini";
    QSettings* pLangConfigIni = new QSettings(sLangIniFile, QSettings::IniFormat);
    QString key = "LanguageName/" + language;
    QString langFileFlag = pLangConfigIni->value(key).toString();
    QString langfile = appDirPath + "/Language/" + moudleName + "_" + langFileFlag + ".qm";
    return langfile;
}

QString Interface::getCurrentLanguage(QString appDirPath)
{
    QString sIniFile = appDirPath + "/System.ini";
    QSettings* pConfigIni = new QSettings(sIniFile, QSettings::IniFormat);
    return pConfigIni->value("Language/UseLanguage").toString();
}

void Interface::mousePressEvent(QMouseEvent* e)
{
    QRect F(ui->TitleDecoration_W->geometry());
    if(F.contains(e->pos()))
    {
        isPressedWidget = true;
        if(e->buttons() == Qt::LeftButton)
        {
            if(F.contains(e->pos()))
            {
                MoveP = e->globalPos() - frameGeometry().topLeft();
                e->accept();
            }
        }
    }
}

void Interface::mouseMoveEvent(QMouseEvent* e)
{
    if(e->buttons() == Qt::LeftButton)
    {
        if(isPressedWidget)
        {
            move(e->globalPos() - MoveP);
            e->accept();
        }
    }
}

void Interface::mouseReleaseEvent(QMouseEvent* e)
{
    Q_UNUSED(e);
    isPressedWidget = false;
}

void Interface::changeEvent(QEvent* e)
{
    switch(e->type())
    {
        case QEvent::LanguageChange:
            onLanguageChange();
            ui->retranslateUi(this);
            break;
        default:
            break;
    }
}

void Interface::closeEvent(QCloseEvent *e)
{
    Q_UNUSED(e);
    // 存入界面的坐标
    QString appPath = QCoreApplication::applicationDirPath();
    // 设置ini文件路径
    QString str = QString("%1\\Tools\\ExampleProgram/InterfaceLocation.ini").arg(appPath);
    QSettings* ini = new QSettings(str, QSettings::IniFormat);
    ini->setValue("emptyExampleWithUI/PosX", this->pos().x());
    ini->setValue("emptyExampleWithUI/PosY", this->pos().y());
    if(ini != nullptr)
    {
        delete ini;
    }
}

void Interface::ModifyCurentSkin(QString str)
{
    ChangeStyleSheet(str);
}

void Interface::CloseButton()
{
    // 用户界面关闭按钮
    RunCallbackFunction(m_strDllPath, 0); // modify by sq 20241111
    // 关闭此页面
    this->close();
}

void Interface::OnRunButtonClicked()
{
    if (!logic.execute()) {
        QMessageBox::critical(this, "Error", logic.lastError());
        return;
    }
    updateResultDisplay();
}

void Interface::initResultTable()
{
    m_resultModel = new QStandardItemModel(this);
    m_resultModel->setColumnCount(7);
    m_resultModel->setHorizontalHeaderLabels(QStringList()
        << "Index" << "LayerName" << "ObjectID_1" << "Position_1"
        << "ObjectID_2" << "Position_2" << "Coverage");
    ui->tableView->setModel(m_resultModel);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 设置 QTableView 黑金样式
    ui->tableView->setStyleSheet(
        "QTableView { border: 1px solid #2c2c2d; background-color: #212123; "
        "gridline-color: #2c2c2d; outline: none; font: 12px; font-family: Segoe UI; "
        "color: #ECEAE6; selection-background-color: #353639; }"
        "QTableView::item { background-color: #212123; color: #ECEAE6; "
        "font: 12px; font-family: Segoe UI; }"
        "QTableView::item:selected { background-color: #353639; font: 12px; "
        "font-family: Segoe UI; color: #ECEAE6; }");

    // 设置表头样式（去除左上角白块）
    ui->tableView->horizontalHeader()->setStyleSheet(
        "QHeaderView { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }"
        "QHeaderView::section { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; "
        "border: 1px solid #2c2c2d; }"
        "QHeaderView::section:checked { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }"
        "QHeaderView::section:!checked { background: #202123; font: 12px; font-family: Segoe UI; color: #ADAAA2; }");

    // 隐藏行号列（去除左上角白块）
    ui->tableView->verticalHeader()->setVisible(false);

    // 设置滚动条样式
    ui->tableView->verticalScrollBar()->setStyleSheet(
        "QScrollBar:vertical { border: 0px; background: #353639; width: 15px; margin: 20px 0px 20px 0px; }"
        "QScrollBar::handle:vertical { background: #47494C; min-height: 20px; border-radius: 2px; }"
        "QScrollBar::add-line:vertical { background: transparent; height: 0px; }"
        "QScrollBar::sub-line:vertical { background: transparent; height: 0px; }"
        "QScrollBar::add-page:vertical { background: #353639; }"
        "QScrollBar::sub-page:vertical { background: #353639; }");
}

void Interface::updateResultDisplay()
{
    const auto& results = logic.results();
    ui->TotalLabel->setText(QString("Total: %1").arg(results.size()));

    int newRowCount = static_cast<int>(results.size());
    int oldRowCount = m_resultModel->rowCount();

    // 复用已有 item 或创建新 item，减少内存分配
    for (int row = 0; row < newRowCount; ++row) {
        const auto& res = results[row];
        for (int col = 0; col < 7; ++col) {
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
                case 6: item->setText(QString("%1%").arg(res.coverage, 0, 'f', 2)); break;
            }
        }
    }

    // 移除多余的行
    if (oldRowCount > newRowCount) {
        m_resultModel->removeRows(newRowCount, oldRowCount - newRowCount);
    }
}
