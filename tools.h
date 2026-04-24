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
    
    static int board_createLayer(void* Board, int& ilayerid, QString layername);
};

#endif // H