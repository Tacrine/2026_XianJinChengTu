#include "logic.h"

logic::logic(QWidget* parent) {

}

int logic::run()
{
    // 在此处填写需要执行的功能

    // vSDK初始化
    QString exePath = QApplication::applicationFilePath();
    uint8_t ret = vSDK.vSDK_Init(exePath.toStdString().c_str());   // 将字符串转换为const char*类型传递给vSDK初始化接口
    if (ret != 1)
    {
        qDebug() << "vSDK初始化失败，错误码: " << ret;
        return -1;  // 初始化失败，返回错误码
    }
    // vSDK初始化完成
    qDebug() << "vSDK初始化完成";

    // 打开Job
    // Job的路径
    const char* JobPath = "F:/VayoPro/DFX MetaLab/Help/Example Program/First_Study_Qt/DEMO.vayo/DEMO.job";
    // Job指针
    void* Job = nullptr;
    // 打开指定位置的Job
    vSDK.vSDK_OpenJob(JobPath, Job);


    // 获取Job中原有的PCB
    void* PCB = nullptr;
    vSDK.vSDK_Job_GetCurrentPcb(Job, PCB);


    // 获取Job中PCB的数量    
    int PCBCount = -1;
    vSDK.vSDK_Job_GetPcbListCount(Job, PCBCount);
    // 打印PCB的数量o
    qDebug() << "PCB数量: " << PCBCount;


    // 向Job中添加一个新的PCB
    const char* newPcbName = "NewPCB";
    void* newPCB = nullptr;
    vSDK.vSDK_Job_AddPcb(Job, newPcbName, newPCB);
    // 保存Job
    vSDK.vSDK_SaveJob();

    // 刷新Job，显示添加结果
    void* Pcb[2] = { PCB, newPCB };
    vSDK.vSDK_UpdateVayoAfterAddPcbs(Job, Pcb, 2);
    vSDK.vSDK_Display_AddPcbContext();


    // 加载层数据
    // 获取PCB中的Board指针
    void* Board = nullptr;
    vSDK.vSDK_Pcb_GetBoard(PCB, Board);
    // 获取Board中层的数量
    int LayerCount = -1;
    vSDK.vSDK_Board_GetLayerListCount(Board, LayerCount);
    // 遍历层的数量，加载每一个层的数据
    for (int index = 0; index < LayerCount; ++index)
    {
        // 获取当前层的指针
        void* Current_Layer = nullptr;
        vSDK.vSDK_Board_GetLayerByIndex(Board, index, Current_Layer);
        
        // 获取层的ID
        int LayerID = -1;
        vSDK.vSDK_Layer_GetLayerID(Current_Layer, LayerID); 
        qDebug() << "当前的层ID: " << LayerID;
        // 通过层的ID加载层数据
        vSDK.vSDK_Layer_LoadLayerByLayerID(Board, LayerID);
    }

    // 使用vSDK生成Job
    // 已有Job的名称
    const char* JobName = "First_Job_Study_Qt.job";
    // 生成的新Job路径
    const char* NewJobPath = "F:/VayoPro/DFX MetaLab/Help/Example Program/First_Study_Qt/DEMO.vayo/newExample.job";

    return 0;
}