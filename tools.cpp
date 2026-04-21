#include "tools.h"

/// @brief tools类的默认构造函数
/// @details 目前为空实现，不进行任何初始化操作
///          类的所有功能通过静态成员函数实现
tools::tools() {}

vSDK& tools::initsdk()
{
    static vSDK vSDK;
    static bool initialized = false;
    if (!initialized) {
        qDebug() << "vSDK初始化";
        initialized = true;
    }
    return vSDK;
}

