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

class Interface : public QWidget
{
    Q_OBJECT

public:
    explicit Interface(QWidget* parent = nullptr, QString dllpath = "");
    ~Interface();

    void GetSystemStyle(QString& str);
    void ChangeStyleSheet(QString str);
    void onLanguageChange();
    QString LanguageFilePath(QString appDirPath, QString moudleName);
    QString getCurrentLanguage(QString appDirPath);

    void SetCallbackPointer(void* callbackPointer) { m_pPoniter = callbackPointer; }

    void RunCallbackFunction(QString dllpath, int status)
    {
        Q_UNUSED(dllpath)
        if (!m_pPoniter) return;
        void (*func)(QString, int) = (void (*)(QString, int)) m_pPoniter;
        func(m_strDllPath, status);
    }

    void* m_pPoniter = nullptr;
    QString m_strDllPath;
    QString m_strLan;
    QTranslator* g_translator = nullptr;

protected:
    void mousePressEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void changeEvent(QEvent* e);
    void closeEvent(QCloseEvent* e);

private slots:
    void ModifyCurentSkin(QString str);
    void CloseButton();
    void OnRunButtonClicked();

private:
    Ui::Interface* ui;
    logic logic;

    QPoint MoveP;
    bool isPressedWidget = false;

    QString usedSkin;
    ChangeStyleThread* thre;

    QStandardItemModel* m_resultModel = nullptr;

    void initResultTable();
    void updateResultDisplay();
};

#endif // INTERFACE_H
