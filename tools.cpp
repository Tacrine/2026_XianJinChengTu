#include "tools.h"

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

void tools::tools_LogInfo(std::string info)
{
    QString qCurrentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    std::string strLogInfo = qCurrentTime.toStdString() + " " + info;
    printf("%s\n", strLogInfo.c_str());
}

int tools::tools_GetBoardLayerCount(void*& Board, void *&Job, void *&Pcb, int &layercount)
{
    //vSDK& v = initsdk();

    // 初始化vSDK
    QString exepath = QApplication::applicationDirPath();
    if (initsdk().vSDK_Init(exepath.toStdString().c_str()) != 1){
        qDebug() << "vSDK初始化失败";
        return -1;
    }

    // 获取并检查当前Job对象是否存在
    if (initsdk().vSDK_GetCurrentJob(Job) != 1){
        qDebug() << "获取当前Job对象失败";
        return -1;
    }

    // 获取并检查当前Pcb列表是否存在
    int pcbCount = 0;
    if (initsdk().vSDK_Job_GetCurrentPcb(Job, Pcb) != 1){
        qDebug() << "获取当前Pcb列表失败";
        return -1;
    }
    char* basePcbName,PcbName;
    if (initsdk().vSDK_Pcb_GetPcbName(Pcb, basePcbName) != 1){
        qDebug() << "获取当前Pcb名称失败";
        return -1;
    }

    // 获取并检查当前Board对象是否存在
    if (initsdk().vSDK_Pcb_GetBoard(Pcb, Board) != 1){
        qDebug() << "获取当前Board对象失败";
        return -1;
    }
    // 返回Board中层的数量
    return initsdk().vSDK_Board_GetLayerListCount(Board, layercount);
}