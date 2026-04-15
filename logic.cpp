#include "logic.h"

logic::logic(QWidget* parent) {
    mainWidget = parent;
}

int logic::run()
{
/*
    // 打开选择文件保存路径窗口
    QString filePath = QFileDialog::getSaveFileName(mainWidget, "Save File", "", "All Files (*);;Text Files (*.txt)");
    if (filePath.isEmpty())
    {
        qDebug() << "用户取消选择文件路径";
        return -1;
    }

    int layerCount = -1;    // 记录层的个数
    if(tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) != 1) // 初始化vSDK并获取当前Board指针,Job指针,Pcb指针和层的个数
    {
        qDebug() << "获取Board层个数失败";
        return -1;
    }

    int partCount = -1;     // 记录Part个数
    if(tools::initsdk().vSDK_Board_GetPartListCount(BOARD_PTR, partCount) != 1) // 初始化vSDK并获取当前Board指针和Part个数
    {
        qDebug() << "获取Board Part个数失败";
        return -1;
    }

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
        double PartPos_X, PartPos_Y, PartAngle = 0;     // 记录原件坐标，方位角
        int LayerSide = -1;      // 记录原件的正方面位置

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

    int layerCount = -1;    // 记录层的个数
    if(tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) != 1) // 初始化vSDK并获取当前Board指针,Job指针,Pcb指针和层的个数
    {
        qDebug() << "获取Board层个数失败";
        return -1;
    }

    // 向Job中添加一个新的PCB
    const char* newPcbName = "NewPCB";
    void* newPCB = nullptr;
    if(tools::initsdk().vSDK_Job_AddPcb(JOB_PTR, newPcbName, newPCB) != 1)
    {
        qDebug() << "向Job中添加一个新的PCB失败";
        return -1;
    }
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

    return 0;
}

int logic::Add_Circle(double circleX, double circleY, double circleDiameter, bool circleFilled,
                      bool circlePositiveNegative, int layerId, int DcodeCount, void *DcodeTable)
{
    // 记录层上新增图形的ObjectID
    int layerObjectId = -1;
    // 记录新增的D码
    void* DCode = nullptr;
    // 记录D码ID
    int DcodeID = -1;

    // 记录新生成的圆形shape的指针
    void *circleShape = nullptr;
    /* 生成圆形shape
     * 参数依次为:圆心X轴坐标,圆心Y轴坐标,圆形直径,图形是正片还是负片(true为正片),图形是否填充(true为填充),生成的图形shape指针
    */
    tools::initsdk().vSDK_Shape_CreateShapeByCircle(circleX, circleY, circleDiameter, circlePositiveNegative, circleFilled, circleShape);
    // 若D码为空
    if (DcodeCount == 0) {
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
        tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
        /* 将shape进行变化
         * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
        */
        tools::initsdk().vSDK_Shape_Transform(circleShape, 0, 0, - circleX, - circleY, outShape);
        /* 向D码中加入shape
         * 参数依次为:D码表指针,D码指针,shape指针
        */
        tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
        /* 新建的D码图形添加完成后,获取D码的ID
         * 参数依次为:D码表指针,D码指针,D码ID
        */
        tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
    }else {
        /* D码表不为空,获取此圆形图形是否已经存在对应的D码
         * 参数依次为:D码表指针,圆心X轴坐标,圆心Y轴指针,圆形直径,D码ID
        */
        tools::initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, 0, 0, circleDiameter, DcodeID);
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
            tools::initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, "1", DCode);
            /* 将shape进行变化
             * 参数依次为:原始shape的指针,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),旋转角度,X轴偏移,Y轴偏移,变化后的shape指针
            */
            tools::initsdk().vSDK_Shape_Transform(circleShape, 0, 0, - circleX, - circleY, outShape);
            /* 向D码中加入shape
             * 参数依次为:D码表指针,D码指针,shape指针
            */
            tools::initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
            /* 新建的D码图形添加完成后,获取D码的ID
             * 参数依次为:D码表指针,D码指针,D码ID
            */
            tools::initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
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