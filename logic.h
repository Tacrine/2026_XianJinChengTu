#ifndef LOGIC_H
#define LOGIC_H

#include <QDebug>
#include <QApplication>
#include "vSDK.h"
#include "toolraattri.h"

class logic
{
public:
    // logic类构造函数
    logic(QWidget* parent);
    // 执行功能
    int run();
private:
    // vSKD对象
    vSDK vSDK;
    // Job工程指针
    void *JOB_PTR = nullptr;
    // PCB指针
    void* PCB_PTR = nullptr;
    // Board指针
    void* BOARD_PTR = nullptr;
};

#endif // LOGIC_H
