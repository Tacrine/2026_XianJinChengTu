#include "logic.h"
#include "toolraattri.h"
#include <QDebug>

logic::logic(QWidget* parent) {}

int logic::run()
{
    // layerCount记录层的个数
    int layerCount = -1;
    // layerId记录层的ID
    int layerId = -1;
    // 初始化vSDK工具类并获取当前的Board指针,Job指针,Pcb指针和层的个数
    if(toolraattri::init_getBoardLayercount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount))
    {
        qDebug() << "vSDK初始化成功";
    }
    
    // 删除Board中层名称为Hello_World的层
    vSDK.vSDK_Board_DeleteLayer(BOARD_PTR, "Hello_World");
    // 在Board中新增名称为Hello_World的层,layerId为新增的层的ID
    if(toolraattri::board_createLayer(BOARD_PTR, layerId, "Hello_World"))
    {
        qDebug() << "新增层成功,layerId:" << layerId << "name:" << "Hello_World";
    }
    // 新增层后,刷新Pcb中的层配置文件,true表示有新增层
    vSDK.vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true);

    // 当层ID大于0时刷新层
    if(layerId > 0) {
        /* 刷新指定的层
         * 参数依次为:待刷新的层的ID,是否显示该层(true为显示)
        */
        vSDK.vSDK_Display_ReloadLayer(layerId, true);
    }

    // 获取元器件数量
    int PartCount = -1;
    vSDK.vSDK_Board_GetPartListCount(BOARD_PTR, PartCount);
    qDebug() << "元器件数量:" << PartCount;



    return 0;
}
