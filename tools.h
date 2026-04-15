#ifndef H
#define H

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

    static vSDK& initsdk();

    static void LogInfo(std::string info); // 打印当前时间

    static int GetBoardLayerCount(void*& Board, void *&Job, void *&Pcb, int &layercount/* int& ilayerid, char* name, int layerType, int layerSide*/);

    static int ReloadLayerByid(void *Board, void *layer, int &layerid);

    static int getLayeridName(void*& Board, int layercount, int &ilayerid, char *name, int layerType);

    static int layerid_getObjCount(void* Board, int layerid, int& iObjCount);

    static int layerid_getLayerGraphicObj(void* Board, int &LayerID, int StartCount,  void *ShapeConter);

    static int board_createLayer(void* Board, int& ilayerid, QString layername);
};

#endif // H