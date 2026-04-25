#include "logic.h"
 
logic::logic(QWidget* parent) {
    mainWidget = parent;
}

int logic::run()
{
//================以下部分是创建窗口-选择保存路径-输出job中元件信息=======================
/*
    // 打开选择文件保存路径窗口
    QString filePath = QFileDialog::getSaveFileName(mainWidget, "Save File", "", "All Files (*);;Text Files (*.txt)");
    if (filePath.isEmpty())
    {
        qDebug() << "用户取消选择文件路径";
        return -1;
    }

    int layerCount = -1;    // 记录层的个数
    if(tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) == 1) // 初始化vSDK并获取当前Board指针,Job指针,Pcb指针和层的个数
        qDebug() << "获取Board层个数成功";

    int partCount = -1;     // 记录Part个数
    if(tools::initsdk().vSDK_Board_GetPartListCount(BOARD_PTR, partCount) == 1) // 初始化vSDK并获取当前Board指针和Part个数
        qDebug() << "获取Board Part个数成功";

    // 输出文本的第一行,信息依次为:元件名称,元件X轴坐标,元件Y轴坐标,元件角度,元件所在的面(T为Top面,B为Bottom面)
    QString heading = "PartName     PartPosX     PartPoxY     PartAngle     LayerSide";
    // 记录所有要输出至文本的字符串的容器
    QStringList charDocker;
    // 写入表头
    charDocker.push_back(heading);
    // 遍历获取到的元器件信息并写入
    for (int i = 0; i < partCount; ++i)
    {
        void* Part_PTR = nullptr;    // 记录Part的指针
        tools::initsdk().vSDK_Board_GetPartByIndex(BOARD_PTR, i, Part_PTR);

        char* PartName_PTR = nullptr;    // 记录PartName的指针
        double PartPos_X, PartPos_Y, PartAngle = 0;     // 记录元件坐标，方位角
        int LayerSide = -1;      // 记录元件的正方面位置

        tools::initsdk().vSDK_Part_GetPartName(Part_PTR, PartName_PTR);     // 获取Part的名称
        tools::initsdk().vSDK_Part_GetPartPos(Part_PTR, PartPos_X, PartPos_Y);      // 获取Part的X，Y坐标
        tools::initsdk().vSDK_Part_GetPartAngle(Part_PTR, PartAngle);      // 获取Part的方位角
        tools::initsdk().vSDK_Part_GetLayerSide(Part_PTR, LayerSide);     // 获取Part所在的面

        // 将获取到的信息转换为QString类型并按照要求格式化
        QString partNameQstr = QString::fromUtf8(PartName_PTR);
        QString partPosXQstr = QString::number(PartPos_X);
        QString partPosYQstr = QString::number(PartPos_Y);
        QString partAngleQstr = QString::number(PartAngle);
        QString layerSideQString = (LayerSide == 1) ? "T" : "B";
        // 将这一组的数据拼凑成字符串
        QString line = partNameQstr + "   " + partPosXQstr + "   " + partPosYQstr + "   " + partAngleQstr + "   " + layerSideQString;
        // 将这一行字符串写入容器中
        charDocker.push_back(line);
        // 打印这一行字符串以供调试
        qDebug() << line;
    }

    // 在选择的路径处生成文件并打开
    TxtFileWriter writer(filePath);
    // 将信息存入文件
    if (writer.writeLines(charDocker)) {
        qDebug() << "成功写入文件:" << filePath;
    } else {
        qDebug() << "写入文件失败";
    }
*/

//=====================以下内容是添加PCB并刷新显示的部分，刷新部分未实现==========================
/*
    int layerCount = -1;    // 记录层的个数
    if(tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) == 1) // 初始化vSDK并获取当前Board指针,Job指针,Pcb指针和层的个数
        qDebug() << "获取Board层个数成功";


    // 向Job中添加一个新的PCB
    const char* newPcbName = "NewPCB";
    void* newPCB = nullptr;
    if(tools::initsdk().vSDK_Job_AddPcb(JOB_PTR, newPcbName, newPCB) == 1)   
        qDebug() << "向Job中添加一个新的PCB成功";

    qDebug() << "即将刷新";
    //tools::initsdk().vSDK_Display_AddPcbContext();    // 用于添加PCB上下文
    //qDebug() << "刷新vSDK_Display_AddPcbContext";

    // 保存原始PCB指针用于更新
    void* Pcb[2] = { PCB_PTR, newPCB };

    // 先刷新Job
    tools::initsdk().vSDK_UpdateVayoAfterAddPcbs(JOB_PTR, Pcb, 2);
    qDebug() << "刷新vSDK_UpdateVayoAfterAddPcbs";

    // 刷新显示
    tools::initsdk().vSDK_Display_Refresh();    // 用于绘制图像后刷新
    qDebug() << "刷新vSDK_Display_Refresh";

    // 保存Job以使更改生效
    tools::initsdk().vSDK_SaveJob();

*/
/*
//=========================以下部分是添加图像部分=========================
    int layerCount = -1, layerID = -1;

    if (tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) == 1)
        qDebug() << "获取Board层个数成功";

    tools::initsdk().vSDK_Board_DeleteLayer(BOARD_PTR, "Hello"); // 删除Board上名为hello的层，layerID为新增的层的ID

    if (tools::board_createLayer(BOARD_PTR, layerID, "Hello") == 1) // 在board上创建名为Hello的层，并给layerID赋值
        qDebug() << "创建新层成功";

    if (tools::initsdk().vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true) == 1) // 新增层后,刷新Pcb中的层配置文件,true表示有新增层
        qDebug() << "刷新Pcb中的层配置文件成功";

    // D码
    int DcodeCount = -1;    // 记录Dcode的个数
    void* DcodeTable_PTR = nullptr;      // D码表指针
    if(tools::initsdk().vSDK_Layer_GetDcodeCountByLayerId(BOARD_PTR, layerID, DcodeCount, DcodeTable_PTR) == 1)
        qDebug() << "根据层ID获取对应的D码表指针和D码个数成功";

    // 向指定的层上添加圆形
    if(logic::Add_Circle(0, 0, 5, true, true, layerID, DcodeCount, DcodeTable_PTR) == 1)
        qDebug() << "添加圆形成功";

    // 向指定的层上添加矩形
    //if (logic::Add_Rectangle(10, 2, 6, 4, true, true, layerID, DcodeCount, DcodeTable_PTR) == 1)
    //    qDebug() << "添加矩形成功";
    int result = logic::Add_Rectangle(10, 2, 6, 4, true, true, layerID, DcodeCount, DcodeTable_PTR);
        qDebug() << "添加矩形结果:" << result;
*/
/*
//=========================以下部分是添加线段部分=========================
    int layerCount = -1, layerID = -1;

    if (tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) == 1)
        qDebug() << "获取Board层个数成功";

    tools::initsdk().vSDK_Board_DeleteLayer(BOARD_PTR, "Hello"); // 删除Board上名为hello的层，layerID为新增的层的ID

    if (tools::board_createLayer(BOARD_PTR, layerID, "Hello") == 1) // 在board上创建名为Hello的层，并给layerID赋值
        qDebug() << "创建新层成功";

    if (tools::initsdk().vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true) == 1) // 新增层后,刷新Pcb中的层配置文件,true表示有新增层
        qDebug() << "刷新Pcb中的层配置文件成功";

    // 向层上添加线段
    // shape指针,记录待添加的线段shape
    void *lineShape = nullptr;
    // 记录线段图形的ObjectID
    int lineLayerObjectID = -1;
    //生成线段shape
    //参数依次为:线段起点X轴坐标,线段起点Y轴坐标,线段终点X轴坐标,线段终点Y轴坐标,
    //线长(矩形线头使用),线宽(矩形线头使用),是否为矩形线头(false则为圆形线头),图形为正片还是负片(true为正片),
    //图形是否填充(true为填充),生成的shape指针.
    if (tools::initsdk().vSDK_Shape_CreateShapeByLine(20, 0, 20, 20, 0.01, 0.01, false, true, true, lineShape) == 1)
        qDebug() << "生成线段shape成功";
    //将生成的线段shape添加至层上
    //参数依次为:Board指针,层ID,NetID,shape指针,新增图形对应的ObjectID
    if (tools::initsdk().vSDK_Layer_AddShapeByLine(BOARD_PTR, layerID, 0, lineShape, lineLayerObjectID) == 1)
        qDebug() << "添加线段成功";
    // 销毁线段shape指针
    tools::initsdk().vSDK_Shape_DestroyShape(lineShape);


    // 向层上添加弧形
    // shape指针,记录待添加的弧形shape
    void* arcShape = nullptr;
    // 记录弧形的ObjectID
    int arcLayerObjectID = -1;
    //生成弧形shape
    //参数依次为:弧形圆心X轴坐标,弧形圆心Y轴坐标,弧形半径,起始弧度,
    //旋转弧度,线长(矩形线头使用),线宽(矩形线头使用),是否为矩形线头(false则为圆形线头),
    //图形为正片还是负片(true为正片),图形是否填充(true为填充),生成的shape指针.
    if (tools::initsdk().vSDK_Shape_CreateShapeByArc(1, -10, 5, 0, M_PI, 0.01, 0.01, true, true, true, arcShape) == 1)
        qDebug() << "生成弧形shape成功";
    //将生成的弧形shape添加至层上
    //参数依次为:Board指针,层ID,NetID,shape指针,新增图形对应的ObjectID
    if (tools::initsdk().vSDK_Layer_AddShapeByArc(BOARD_PTR, layerID, 0, arcShape, arcLayerObjectID) == 1)
        qDebug() << "添加弧形成功";
    // 销毁弧形shape指针
    tools::initsdk().vSDK_Shape_DestroyShape(arcShape);


    // 向层上添加多边形
    // shape指针,记录待添加的多边形shape
    void *ploygonShape = nullptr;
    // 记录多边形的ObjectID
    int ploygonLayerObjectID = -1;
    // ArcOrPoint指针,记录待生成的多边形的每一个点
    void *iArcOrPoint = nullptr;
    // 记录多边形点的个数
    int pointCount = -1;
    // 初始化ArcOrPoint
    tools::initsdk().vSDK_Shape_CreateArcOrPoints(iArcOrPoint);
    // 记录弧点半径
    double Radius = 0;
    // 记录弧点起始弧度
    double StartAngle = 0;
    // 记录弧点旋转弧度
    double AngleRotate = 0;
    // 记录图形是正片还是负片(true为正片)
    bool PositiveNegative = true;
    // 记录图形是否填充(true为填充)
    bool Filled = true;
    //向ArcOrPoint中添加多边形的顶点
    // 参数依次为:ArcOrPoint指针,顶点X轴坐标(或弧点圆心X轴坐标),顶点Y轴坐标(或弧点圆心Y轴坐标),弧点半径,弧点起始弧度,弧点旋转弧度,点的个数
    //
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 10, -2, Radius, StartAngle, AngleRotate, pointCount);
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 12, -2, Radius, StartAngle, AngleRotate, pointCount);
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 14, -4, Radius, StartAngle, AngleRotate, pointCount);
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 12, -6, Radius, StartAngle, AngleRotate, pointCount);
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 10, -6, Radius, StartAngle, AngleRotate, pointCount);
    tools::initsdk().vSDK_Shape_AddArcOrPoint(iArcOrPoint, 8, -4, Radius, StartAngle, AngleRotate, pointCount);
    // 根据ArcOrPoint中的点生成多边形shape
    // 参数依次为:ArcOrPoint指针,点的个数,图形是正片还是负片(true为正片),图形是否填充(true为填充),生成的图形shape指针
    //
    tools::initsdk().vSDK_Shape_CreateShapeByPolygon(iArcOrPoint, pointCount, PositiveNegative, Filled, ploygonShape);
    // 将生成的弧形shape添加至层上
    // 参数依次为:Board指针,层ID,NetID,是否为嵌套多边形(不是则传nullptr),shape指针,新增图形对应的ObjectID
    //
    if(tools::initsdk().vSDK_Layer_AddShapeByPolygon(BOARD_PTR, layerID, 0, nullptr, ploygonShape, ploygonLayerObjectID))
    {
        // 添加成功后的处理
        qDebug() << "添加多边形成功";
    }
    // 销毁多边形shape指针
    tools::initsdk().vSDK_Shape_DestroyShape(ploygonShape);
    // 销毁ArcOrPoint指针
    tools::initsdk().vSDK_Shape_DestroyArcOrPoints(iArcOrPoint);
*/

    // 当层ID大于0时刷新层
    if (layerID >= 0)
    {
        // 刷新指定的层
        // 参数依次为:待刷新的层的ID,是否显示该层(true为显示)
        //
        tools::initsdk().vSDK_Display_ReloadLayer(layerID, true);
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

