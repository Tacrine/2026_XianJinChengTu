#ifndef LOGIC_H
#define LOGIC_H

#include <QDebug>
#include <QApplication>
#include "vSDK.h"

class logic
{
public:
    // logic类构造函数
    logic(QWidget* parent);
    // 执行功能
    int run();
private:
    // vSDK工具类
    vSDK vSDK;
};

#endif // LOGIC_H
