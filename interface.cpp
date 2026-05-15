#include "interface.h"
#include "ui_interface.h"
#include <QMouseEvent>
#include <QSettings>
#include <QTextCodec>
#include <QScrollBar>
#include <QMessageBox>
#include <QHeaderView>
#include <QFile>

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

    ui->Run->setStyleSheet(
        "QPushButton { font-family: Segoe UI; font-size: 13px; color: #4E3413; "
        "border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:hover { color: #835D2C; border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:pressed { color: #835D2C; border-image: url(:/new/prefix1/GoldIcon/big_button.png); }"
        "QPushButton:disabled { color: rgba(78, 52, 19, 0.5); "
        "border-image: url(:/new/prefix1/GoldIcon/big_button_disable.png); }");

    initResultTable();
    onLanguageChange();
}

Interface::~Interface()
{
    delete ui;
}

void Interface::GetSystemStyle(QString& str)
{
    QSettings settings(QCoreApplication::applicationDirPath() + "/system.ini", QSettings::IniFormat);
    settings.setIniCodec(QTextCodec::codecForName("UTF_8"));
    settings.beginGroup("Skin");
    str = settings.value("UseSkin").toString();
    settings.endGroup();
}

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

QString Interface::LanguageFilePath(QString appDirPath, QString moudleName)
{
    QString language = getCurrentLanguage(appDirPath);
    QSettings ini(appDirPath + "/Language/languages.ini", QSettings::IniFormat);
    QString flag = ini.value("LanguageName/" + language).toString();
    return appDirPath + "/Language/" + moudleName + "_" + flag + ".qm";
}

QString Interface::getCurrentLanguage(QString appDirPath)
{
    QSettings ini(appDirPath + "/System.ini", QSettings::IniFormat);
    return ini.value("Language/UseLanguage").toString();
}

void Interface::mousePressEvent(QMouseEvent* e)
{
    QRect r = ui->TitleDecoration_W->geometry();
    if (r.contains(e->pos()) && e->buttons() == Qt::LeftButton) {
        isPressedWidget = true;
        MoveP = e->globalPos() - frameGeometry().topLeft();
        e->accept();
    }
}

void Interface::mouseMoveEvent(QMouseEvent* e)
{
    if (isPressedWidget && e->buttons() == Qt::LeftButton) {
        move(e->globalPos() - MoveP);
        e->accept();
    }
}

void Interface::mouseReleaseEvent(QMouseEvent* e)
{
    Q_UNUSED(e);
    isPressedWidget = false;
}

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

void Interface::closeEvent(QCloseEvent* e)
{
    Q_UNUSED(e);
    QSettings ini(QString("%1\\Tools\\ExampleProgram/InterfaceLocation.ini")
                      .arg(QCoreApplication::applicationDirPath()),
                  QSettings::IniFormat);
    ini.setValue("emptyExampleWithUI/PosX", pos().x());
    ini.setValue("emptyExampleWithUI/PosY", pos().y());
}

void Interface::ModifyCurentSkin(QString str)
{
    ChangeStyleSheet(str);
}

void Interface::CloseButton()
{
    RunCallbackFunction(m_strDllPath, 0);
    close();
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

void Interface::updateResultDisplay()
{
    const auto& results = logic.results();
    ui->TotalLabel->setText(QString("Total: %1").arg(results.size()));

    int newRowCount = static_cast<int>(results.size());
    int oldRowCount = m_resultModel->rowCount();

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

    if (oldRowCount > newRowCount)
        m_resultModel->removeRows(newRowCount, oldRowCount - newRowCount);
}
