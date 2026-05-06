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

    //============ 开启多选模式 ================
    tools::initsdk().vSDK_Display_SetMulipleShapeButtonStatus(true);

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

    // 获取元器件数量
    int PartCount = -1;
    tools::initsdk().vSDK_Board_GetPartListCount(BOARD_PTR, PartCount);
    qDebug() << "元器件数量:" << PartCount;

    //设置HighLight为不同类型，使得器件，引脚等多个对象可以高亮显示
    int HightLightType = 4;
    if(HightLightType == 1)
    {
        //高亮元件
        tools::initsdk().vSDK_Display_UnHighlight2Parts();      // 清除之前高亮
        // 设置选择模式为元件模式
        tools::initsdk().vSDK_Display_SetSelectMode(2);
        // 将要高亮元件的ID存入数组
        // 设置元件ID号
        int PartCount = 3;
        int PartID[] = {1, 2, 3};
        // 设置高亮颜色
        vSDK::TAG_COLOR color;
        color.tag_nBlue = 255;
        color.tag_nGreen = 255;
        color.tag_nRed = 255;

        tools::initsdk().vSDK_Display_Highlight2Parts(PartCount, PartID,
                                                      color, true, color, true, color, true,
                                                      color, true, color, true, color, true,
                                                      color, true, color, true);
    }
    else if (HightLightType ==3)
    {
        // 高亮网络
        tools::initsdk().vSDK_Display_UnHighlight2Parts();      // 清除之前高亮
        // 设置选择模式为信号模式
        tools::initsdk().vSDK_Display_SetSelectMode(4);
        // 设置要高亮网络所在的层ID
        int LayerID = 4;
        // 要高亮网络ID的数组及网络数量
        int NetCount = 3;
        int NetID[] = {1, 2, 3};
        // 设置高亮颜色
        vSDK::TAG_COLOR color;
        color.tag_nBlue = 255;
        color.tag_nGreen = 255;
        color.tag_nRed = 255;
        color.tag_nAlpha = 255;
        tools::initsdk().vSDK_Display_Highlight2Signals(LayerID, NetCount, NetID, color);
    } 
    
    //TODO: 高亮网络,视频13
    //TODO: 
    else if(HightLightType == 4)
    {
        // 高亮层上对象
        tools::initsdk().vSDK_Display_UnHighlight2Features();   // 清楚多余高亮
        // 设置选择模式为对象模式
        tools::initsdk().vSDK_Display_SetSelectMode(5);
        // 要高亮的对象所在的层ID
        int LayerID = 4;
        //要高亮对象的ID的数组
        int FeatureCount = 3;
        int FeatureID[] = {1, 2, 3};
        // 设置高亮颜色
        vSDK::TAG_COLOR color;
        color.tag_nBlue = 255;
        color.tag_nGreen = 255;
        color.tag_nRed = 255;
        color.tag_nAlpha = 255;
        tools::initsdk().vSDK_Display_Highlight2FeaturesByObjectId(LayerID, FeatureCount, FeatureID, color);
    }
    return 0;
}


//===================以下是添加图形的函数====================
int logic::Add_Circle(double circleX, double circleY, double circleDiameter, bool circleFilled,
                      bool circlePositiveNegative, int layerId, int DcodeCount, void *DcodeTable)
{
    // 记录层上新增图形的ObjectID
    int layerObjectId = -1;
    // 记录新增的D码
    void* DcodeTable_PTR = nullptr;
    // 记录D码ID
    int DcodeID = -1;

    // 记录新生成的圆形shape的指针
    void *circleShape = nullptr;
    /* 生成圆形shape
     * 参数依次为:圆心X轴坐标,圆心Y轴坐标,圆形直径,图形是正片还是负片(true为正片),图形是否填充(true为填充),生成的图形shape指针
    */
    tools::initsdk().vSDK_Shape_CreateShapeByCircle(circleX, circleY, circleDiameter, circlePositiveNegative, circleFilled, circleShape);
    // 若D码为空
    if (DcodeCount == 0) 
    {
        // 生成新的D码
        // 生成D码的名称,并将数据类型转换为char*
        QString DcodeNametemp = "Circle" + QString::number(circleDiameter);
        QByteArray temp = DcodeNametemp.toUtf8();
        char* DcodeName = temp.data();
        // 用于生成D码的shape
        void* outShape = nullptr;
        /* 在D码表中生成新的D码
         * 参数依次为:D码表指针,新增的D码的名称,D码的别名,生成的D码指针
        */
        tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DcodeTable_PTR);
        /* 将shape进行变化
         * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
        */
        tools::initsdk().vSDK_Shape_Transform(circleShape, 0, 0, - circleX, - circleY, outShape);
        /* 向D码中加入shape
         * 参数依次为:D码表指针,D码指针,shape指针
        */
        tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DcodeTable_PTR, outShape);
        /* 新建的D码图形添加完成后,获取D码的ID
         * 参数依次为:D码表指针,D码指针,D码ID
        */
        tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DcodeTable_PTR, DcodeID);
    }else 
    {
        /* D码表不为空,获取此圆形图形是否已经存在对应的D码
         * 参数依次为:D码表指针,圆心X轴坐标,圆心Y轴指针,圆形直径,D码ID
        */
        if(tools::initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, 0, 0, circleDiameter, DcodeID) == 1)
            qDebug() << "获取此圆形图形对应的D码ID成功";
        // 若不存在对应的D码
        if (DcodeID < 0) {
            // 生成新的D码
            // 生成D码的名称,并将数据类型转换为char*
            QString DcodeNametemp = "Circle" + QString::number(circleDiameter);
            QByteArray temp = DcodeNametemp.toUtf8();
            char* DcodeName = temp.data();
            // 用于生成D码的shape
            void *outShape = nullptr;
            /* 在D码表中生成新的D码
             * 参数依次为:D码表指针,新增的D码的名称,D码的别名,生成的D码指针
            */
            tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, "1", DcodeTable_PTR);
            /* 将shape进行变化
             * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
            */
            tools::initsdk().vSDK_Shape_Transform(circleShape, 0, 0, - circleX, - circleY, outShape);
            /* 向D码中加入shape
             * 参数依次为:D码表指针,D码指针,shape指针
            */
            tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DcodeTable_PTR, outShape);
            /* 新建的D码图形添加完成后,获取D码的ID
             * 参数依次为:D码表指针,D码指针,D码ID
            */
            tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DcodeTable_PTR, DcodeID);
        }
    }
    /* 根据D码向层上添加图形
     * 参数依次为:Board指针,层ID,NetID,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),
     * 旋转角度,D码ID,图形是正片还是负片(true为正片),图形添加位置X轴坐标,
     * 图形添加位置Y轴坐标,新增图形的ObjectID
    */
    tools::initsdk().vSDK_Layer_AddShapeByDcode(BOARD_PTR, layerId, 0, 0,
                                                0, DcodeID, circlePositiveNegative, circleX,
                                                circleY, layerObjectId);
    // 销毁圆形shape
    tools::initsdk().vSDK_Shape_DestroyShape(circleShape);
    // 返回新增图形的ObjectID
    return layerObjectId;
}

int logic::Add_Rectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled,
                         int layerId, int DcodeCount, void *DcodeTable)
{
    // 记录层上新增图形的ObjectID
    int layerObjectId = -1;
    // 记录新增的D码
    void* DcodeTable_PTR = nullptr;
    // 记录D码ID
    int DcodeID = -1;

    // 记录新生成的矩形shape的指针
    void *shape = nullptr;
    /* 生成矩形shape
     * 参数依次为:矩形中心点X轴坐标,矩形中心点Y轴坐标,矩形长,矩形宽,图形是正片还是负片(true为正片),图形是否填充(true为填充),生成的图形shape指针
    */
    tools::initsdk().vSDK_Shape_CreateShapeByRectangle(CenterX, CenterY, Length, Width, PositiveNegative, Filled, shape);
    // 若D码为空
    if (DcodeCount == 0) {
        // 生成新的D码
        // 生成D码的名称,并将数据类型转换为char*
        QString DcodeNametemp = "Rectangle" + QString::number(CenterX) + QString::number(CenterY) + QString::number(Length) + QString::number(Width);
        QByteArray temp = DcodeNametemp.toUtf8();
        char* DcodeName = temp.data();
        /* 在D码表中生成新的D码
         * 参数依次为:D码表指针,新增的D码的名称,D码的别名,生成的D码指针
        */
        if(tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DcodeTable_PTR) != 1){    
            qDebug() << "创建D码失败";
            return -1;
        }
        // 用于生成D码的shape
        void *outShape = nullptr;
        /* 将shape进行变化
         * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
         */
        // if(tools::initsdk().vSDK_Shape_Transform(shape, 0, 0, - CenterX, - CenterY, outShape) != 1){
        //     qDebug() << "形状变换失败1";
        //     //return -1;
        // }
        int transformResult = tools::initsdk().vSDK_Shape_Transform(shape, 0, 0, -CenterX, -CenterY, outShape);
        qDebug() << "[Debug] Shape Transform result:" << transformResult << "outShape:" << outShape << "input shape:" << shape;
        if (transformResult != 1)
        {
            qDebug() << "形状变换失败，但继续执行...";
            // return -1;
        }


        /* 向D码中加入shape
         * 参数依次为:D码表指针,D码指针,shape指针
        */
        //if(tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DcodeTable_PTR, outShape) != 1){
        //    qDebug() << "向D码中加入shape失败1";
        //    //return -1;
        //}
        int addShapeResult = tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DcodeTable_PTR, outShape);
        qDebug() << "[Debug] Add Dcode Shape result:" << addShapeResult;
        if (addShapeResult != 1)
        {
            qDebug() << "向D码中加入shape失败，但继续执行...";
            // return -1;
        }

        /* 新建的D码图形添加完成后,获取D码的ID
         * 参数依次为:D码表指针,D码指针,D码ID
        */
        if(tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DcodeTable_PTR, DcodeID) != 1){
            qDebug() << "获取D码ID失败，但继续执行...";
            //return -1;
        }
    }
    else
    {
        /* D码表不为空,获取此矩形图形是否已经存在对应的D码
         * 参数依次为:D码表指针,矩形中心点X轴坐标,矩形中心点Y轴坐标,矩形长,矩形宽,D码ID
         */
        if (tools::initsdk().vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable, 0, 0, Length, Width, DcodeID) != 1){
            qDebug() << "获取此矩形图形对应的D码ID失败";
            //return -1;
        }
        // 若不存在对应的D码
        if (DcodeID < 0)
        {
            // 生成新的D码
            // 生成D码的名称,并将数据类型转换为char*
            QString DcodeNametemp = "Rectangle" + QString::number(CenterX) + QString::number(CenterY) + QString::number(Length) + QString::number(Width);
            QByteArray temp = DcodeNametemp.toUtf8();
            char *DcodeName = temp.data();
            /* 在D码表中生成新的D码
             * 参数依次为:D码表指针,新增的D码的名称,D码的别名,生成的D码指针
             */
            if (tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DcodeTable_PTR) != 1){
                qDebug() << "创建D码失败";
                return -1;
            }
            // 用于生成D码的shape
            void *outShape = nullptr;
            /* 将shape进行变化
             * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
             */
            if (tools::initsdk().vSDK_Shape_Transform(shape, 0, 0, -CenterX, -CenterY, outShape) != 1){
                qDebug() << "形状变换失败";
                return -1;
            }
            /* 向D码中加入shape
             * 参数依次为:D码表指针,D码指针,shape指针
             */
            if (tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DcodeTable_PTR, outShape) != 1){
                qDebug() << "向D码中加入shape失败";
                return -1;
            }
            /* 新建的D码图形添加完成后,获取D码的ID
             * 参数依次为:D码表指针,D码指针,D码ID
             */
            if (tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DcodeTable_PTR, DcodeID) != 1){
                qDebug() << "获取D码ID失败";
                return -1;
            }
        }
    }
    /* 根据D码向层上添加图形
     * 参数依次为:Board指针,层ID,NetID,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),
     * 旋转角度,D码ID,图形是正片还是负片(true为正片),图形添加位置X轴坐标,
     * 图形添加位置Y轴坐标,新增图形的ObjectID
     */
    tools::initsdk().vSDK_Layer_AddShapeByDcode(BOARD_PTR, layerId, 0, 0,
                                                0, DcodeID, PositiveNegative, CenterX,
                                                CenterY, layerObjectId);
    // 销毁矩形shape
    tools::initsdk().vSDK_Shape_DestroyShape(shape);

    // 返回新增图形的ObjectID
    return layerObjectId;
}

