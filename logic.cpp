#include "logic.h"

logic::logic(QWidget* parent) {
    mainWidget = parent;
}

int logic::run()
{
    // 初始化vSDK
    QString exepath = QApplication::applicationDirPath();
    if (tools::initsdk().vSDK_Init(exepath.toStdString().c_str()) != 1){
        qDebug() << "vSDK初始化失败";
        return -1;
    }

    // 获取并检查当前Job对象是否存在
    if (tools::initsdk().vSDK_GetCurrentJob(JOB_PTR) != 1){
        qDebug() << "获取当前Job对象失败";
        return -1;
    }

    // 获取并检查当前Pcb列表是否存在
    int pcbCount = 0;
    if (tools::initsdk().vSDK_Job_GetCurrentPcb(JOB_PTR, PCB_PTR) != 1){
        qDebug() << "获取当前Pcb列表失败";
        return -1;
    }

    // 获取并检查当前Board对象是否存在
    if (tools::initsdk().vSDK_Pcb_GetBoard(PCB_PTR, BOARD_PTR) != 1){
        qDebug() << "获取当前Board对象失败";
        return -1;
    }

    // 获取元件的外形数据
    // 获取元器件数量
    int PartCount = -1;
    tools::initsdk().vSDK_Board_GetPartListCount(BOARD_PTR, PartCount);
    qDebug() << "元器件数量:" << PartCount;

    // 记录目标层的ID
    int targetLayerID_Top = -1, targetLayerID_Bottom = -1;

    // 获取BOARD中层的数量
    int LayerCount = -1;
    if (tools::initsdk().vSDK_Board_GetLayerListCount(BOARD_PTR, LayerCount) != 1){
        qDebug() << "获取BOARD中层的数量失败";
        return -1;
    }
    qDebug() << "BOARD中层的数量:" << LayerCount;

    // 遍历所有层，获取Top和Bottom SP层
    qDebug() << "开始遍历所有层，以获取Top SP和Bottom SP层";
    for(int j = 0; j < LayerCount; ++j)
    {
        // 获取层的指针
        void* targetLayer_PTR = nullptr;
        if(tools::initsdk().vSDK_Board_GetLayerByIndex(BOARD_PTR, j, targetLayer_PTR) != 1){
            qDebug() << "获取层指针失败";
            return -1;
        }
        // 获取层的类型
        int targetLayerType = -1;
        tools::initsdk().vSDK_Layer_GetLayerType(targetLayer_PTR, targetLayerType);
        qDebug() <<  "当前层的类型是" << targetLayerType;
        if(targetLayerType == 7)
        {
            // 当前Layer为SP层
            // 获取当前层所在的面
            int targetLayerSide = -1;
            tools::initsdk().vSDK_Layer_GetLayerSide(targetLayer_PTR, targetLayerSide);
            if(targetLayerSide == 1)
            {
                // Top面
                qDebug() << "当前层的面是" << targetLayerSide;
                // 记录Top面的ID
                if(tools::initsdk().vSDK_Layer_GetLayerID(targetLayer_PTR, targetLayerID_Top) != 1){
                    qDebug() << "获取Top面ID失败";
                    return -1;
                }
            }
            else if(targetLayerSide == 3)
            {
                // Bottom面
                qDebug() << "当前层的面是" << targetLayerSide;
                // 记录Bottom面的ID
                if(tools::initsdk().vSDK_Layer_GetLayerID(targetLayer_PTR, targetLayerID_Bottom) != 1){
                    qDebug() << "获取Bottom面ID失败";
                    return -1;
                }
            }
            if((targetLayerID_Top != -1) && (targetLayerID_Bottom != -1))
            {
                // TopSP层和BottomSP层获取到后退出循环
                qDebug() << "获取到Top的ID:" << targetLayerID_Top << "Bottom的ID:" << targetLayerID_Bottom;
                break;
            }
        }
    }

    // 遍历获取所有元器件的外形数据
    for(int i = 0; i < PartCount; ++i)
    {
        //获取元件指针
        void* Part_PTR = nullptr;
        tools::initsdk().vSDK_Board_GetPartByIndex(BOARD_PTR, i, Part_PTR);

        //获取元件ID
        int PartID = -1;
        tools::initsdk().vSDK_Pin_GetPinID(Part_PTR, PartID);

        //获取元件的封装形状
        void* PackageShapes_PTR = nullptr;
        tools::initsdk().vSDK_Board_Part_GetPackageShapesByID(BOARD_PTR, PartID, PackageShapes_PTR);
        // 获取封装形状中外框Shape的数量
        int ShapeCount = -1;
        tools::initsdk().vSDK_PackageShapes_GetOutlineShapeCount(PackageShapes_PTR, ShapeCount);
    }
    // 加载层数据
    tools::initsdk().vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, targetLayerID_Top);
    tools::initsdk().vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, targetLayerID_Bottom);

    // 获取层上对象的数量
    int Top_ObjectCount = -1, Bottom_ObjectCount = -1;
    tools::initsdk().vSDK_Layer_GetLayerObjectCount(BOARD_PTR, targetLayerID_Top, Top_ObjectCount);
    qDebug() << "Top层上对象的数量:" << Top_ObjectCount;
    tools::initsdk().vSDK_Layer_GetLayerObjectCount(BOARD_PTR, targetLayerID_Bottom, Bottom_ObjectCount);
    qDebug() << "Bottom层上对象的数量:" << Bottom_ObjectCount;
    
    // 初始化ShapeConter指针,用于存储层上对象的信息
    void* Top_ShapeConter_PTR = nullptr,*Bottom_ShapeConter_PTR = nullptr;
    tools::initsdk().vSDK_CreateShapeConter(Top_ShapeConter_PTR);
    tools::initsdk().vSDK_CreateShapeConter(Bottom_ShapeConter_PTR);

    // 层上对象的图形数据存入ShapeConter中
    for(int i = 0; i < Top_ObjectCount; ++i)
    {
        tools::initsdk().vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, i + 1, targetLayerID_Top, i + 1, 0, Top_ShapeConter_PTR);
    }
    for(int i = 0; i < Bottom_ObjectCount; ++i)
    {
        tools::initsdk().vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, i + 1, targetLayerID_Bottom, i + 1, 0, Bottom_ShapeConter_PTR);
    }

    // 初始化记录碰撞结果的数组OBJ_to_OBJDIS_List
    void* OBJ_to_OBJDIS_List_PTR = nullptr;
    tools::initsdk().vSDK_Create_CALC_OBJTOOBJ_DIS_List(OBJ_to_OBJDIS_List_PTR);
    // 记录碰撞结果的数量
    int ShapeCollisionResult_Num = -1;
    // 计算碰撞结果的数量
    tools::initsdk().vSDK_ShapeConter_GetTouch(Top_ShapeConter_PTR, Bottom_ShapeConter_PTR, OBJ_to_OBJDIS_List_PTR, ShapeCollisionResult_Num);
    qDebug() << "碰撞结果的数量:" << ShapeCollisionResult_Num;
    // 获取碰撞结果
    for(int i = 0; i < ShapeCollisionResult_Num; ++i)
    {
        // 碰撞图形在各自ShapeConter中的序号
        // 其中Aobj对应的图形来自Bottom_ShapeConter_PTR，Bobj对应的图形来自Top_ShapeConter_PTR
        int Aobj = -1, Bobj = -1;
        // 碰撞图形的中心点坐标和这两个图形的距离
        // 其中Axmindis，Aymindis对应Aobj，Bxmindis，Bymindis对应Bobj
        double Axmindis = 0, Aymindis = 0, Bxmindis = 0, Bymindis = 0, Dis = 0;
        tools::initsdk().vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(OBJ_to_OBJDIS_List_PTR, i, Aobj, Axmindis, Aymindis, Bobj, Bxmindis, Bymindis, Dis);
        // 获取相碰对象的ObjectID
        int ObjID_TOP = Bobj, ObjID_BOTTOM = Aobj;
        // 将碰撞结果输出到终端
        qDebug() << "碰撞" << "ObjID_TOP:" << ObjID_TOP << "ObjID_BOTTOM:" << ObjID_BOTTOM;
    }

    qDebug() << "计算完毕.释放内存";
    // 释放OBJ_to_OBJDIS_List_PTR
    tools::initsdk().vSDK_Delete_ShapeConter(Top_ShapeConter_PTR);
    tools::initsdk().vSDK_Delete_ShapeConter(Bottom_ShapeConter_PTR);
    // 释放OBJ_to_OBJDIS_List_PTR
    tools::initsdk().vSDK_Delete_CALC_OBJTOOBJ_DIS_List(OBJ_to_OBJDIS_List_PTR);

    return 0;
}
