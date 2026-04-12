#ifndef TOOLS_H
#define TOOLS_H

#include <QString>
#include <QDateTime>
#include <QSettings>
#include <QLabel>
#include <QApplication>
#include <QDebug>
#include <cmath>
#include <QtMath>

#include <vSDK.h>

class tools
{
public:
    tools();

    static void tools_LogInfo(std::string info); // 打印当前时间

    static int tools_GetBoardLayerCount(void*& Board, void *&Job, void *&Pcb, int &layercount/* int& ilayerid, char* name, int layerType, int layerSide*/);

    static vSDK& initsdk();
};

#endif // TOOLS_H