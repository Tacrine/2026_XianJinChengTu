#include "logic.h"
#include <QMap>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QIODevice>
 
logic::logic(QWidget* parent) {
    mainWidget = parent;
}

int logic::run()
{
    // 初始化vSDK并获取当前Board/Job/Pcb信息
    int layerCount = -1;
    if (tools::GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) != 1)
    {
        qDebug() << "初始化vSDK或获取Board信息失败";
        return -1;
    }
    // 弹出文件选择对话框，选择要导入的Gerber文件（如 task2.gbr）
    QString filePath = QFileDialog::getOpenFileName(mainWidget,
                                                    "选择Gerber文件",
                                                    "",
                                                    "Gerber Files (*.gbr);;All Files (*)");
    if (filePath.isEmpty())
    {
        qDebug() << "用户取消选择文件";
        return -1;
    }
    // 导入Gerber文件
    QString exePath = QApplication::applicationDirPath();
    int newLayerID = -1;
    int result = tools::initsdk().vSDK_AutoImportGerberOrDrill(
        PCB_PTR,                                    // Pcb指针
        exePath.toStdString().c_str(),              // Exe路径
        filePath.toStdString().c_str(),             // Gerber文件全路径
        1,                                          // 1: Gerber(RS-274-X)
        1,                                          // Drill单位: MM(默认值)
        1,                                          // Drill补零模式: front(默认值)
        0, 0, 0, 0,                                 // Drill零点参数(默认值)
        newLayerID);                                // 输出: 新层ID

    if (result == 1)
    {
        // 刷新层显示
        if (newLayerID >= 0)
        {
            tools::initsdk().vSDK_Display_ReloadLayer(newLayerID, true);
        }
        tools::initsdk().vSDK_Display_Refresh();

        //================= 遍历新层图形并计算每对最小距离 =================
        // 1. 加载新层数据
        tools::initsdk().vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, newLayerID);

        // 2. 获取层上对象数量
        int objCount = 0;
        if (tools::initsdk().vSDK_Layer_GetLayerObjectCount(BOARD_PTR, newLayerID, objCount) != 1)
        {
            qDebug() << "获取新层对象数量失败";
            return -1;
        }
        if (objCount < 2)
        {
            qDebug() << "层上图形数量不足2个，无法计算距离";
        }
        else
        {
            // 3. 获取层名称
            void* layerPtr = nullptr;
            char* layerNameCStr = nullptr;
            tools::initsdk().vSDK_Board_GetLayerByID(BOARD_PTR, newLayerID, layerPtr);
            tools::initsdk().vSDK_Layer_GetLayerName(layerPtr, layerNameCStr);
            QString layerName = QString::fromUtf8(layerNameCStr);

            // 4. 创建 ShapeConter，将所有对象加入
            void* shapeConter = nullptr;
            tools::initsdk().vSDK_CreateShapeConter(shapeConter);

            for (int i = 0; i < objCount; ++i)
            {
                int iObjid = i + 1;          // 对象索引从1开始
                int curData = iObjid;        // 编号，用于距离计算结果识别
                tools::initsdk().vSDK_Layer_GetLayerObjectToShapeConter(
                    BOARD_PTR, 1, curData, newLayerID, iObjid, 0, shapeConter);
            }

            // 5. 创建距离结果列表
            void* disList = nullptr;
            tools::initsdk().vSDK_Create_CALC_OBJTOOBJ_DIS_List(disList);

            // 6. 计算距离，只获取 0 <= dis < 1.0 mm 的结果
            int disCount = 0;
            double dMin = 0.0;
            double dMax = 1.0; // 小于1mm
            tools::initsdk().vSDK_ShapeConter_GetDistance(
                shapeConter, shapeConter, dMin, dMax, disList, disCount);
            // 7. 遍历结果，去重并保留每对的最小距离
            QMap<QString, double> pairMinDis;
            QMap<QString, int>    pairId1;
            QMap<QString, int>    pairId2;
            QMap<QString, double> pairAx;
            QMap<QString, double> pairAy;
            QMap<QString, double> pairBx;
            QMap<QString, double> pairBy;

            for (int i = 0; i < disCount; ++i)
            {
                int aobj = 0, bobj = 0;
                double ax = 0, ay = 0, bx = 0, by = 0, dis = 0;
                tools::initsdk().vSDK_CALC_OBJTOOBJ_DIS_List_GetValueByIndex(
                    disList, i, aobj, ax, ay, bobj, bx, by, dis);

                if (aobj == bobj) continue; // 跳过自身

                int id1 = qMin(aobj, bobj);
                int id2 = qMax(aobj, bobj);
                QString key = QString("%1-%2").arg(id1).arg(id2);

                if (!pairMinDis.contains(key) || dis < pairMinDis[key])
                {
                    pairMinDis[key] = dis;
                    pairId1[key]    = id1;
                    pairId2[key]    = id2;
                    pairAx[key]     = ax;
                    pairAy[key]     = ay;
                    pairBx[key]     = bx;
                    pairBy[key]     = by;
                }
            }

            // 8. 输出结果（坐标和距离保留6位小数），同时写入CSV
            QString csvPath = "F:/Downloads/2026_vayoInc/Feat_Dev/Qt_AND_vSDK/build/result.csv";
            QFile::remove(csvPath);
            QFile csvFile(csvPath);
            bool csvOpened = csvFile.open(QIODevice::WriteOnly | QIODevice::Text);
            QTextStream csvOut(&csvFile);
            if (csvOpened)
            {
                csvOut.setCodec("UTF-8");
                csvOut << "层名称,第一个图形ObjectID,第一个图形X坐标,第一个图形Y坐标,"
                          "第二个图形ObjectID,第二个图形X坐标,第二个图形Y坐标,最小距离\n";
            }

            for (auto it = pairMinDis.begin(); it != pairMinDis.end(); ++it)
            {
                const QString& key = it.key();
                double dis = it.value();
                int id1 = pairId1[key];
                int id2 = pairId2[key];

                QString axStr = QString::number(pairAx[key], 'f', 6);
                QString ayStr = QString::number(pairAy[key], 'f', 6);
                QString bxStr = QString::number(pairBx[key], 'f', 6);
                QString byStr = QString::number(pairBy[key], 'f', 6);
                QString disStr = QString::number(dis, 'f', 6);

                QString line = QString("层名称:%1, 第一个图形ObjectID:%2, 坐标(%3,%4), "
                                       "第二个图形ObjectID:%5, 坐标(%6,%7), 最小距离:%8")
                                   .arg(layerName).arg(id1).arg(axStr).arg(ayStr)
                                   .arg(id2).arg(bxStr).arg(byStr).arg(disStr);
                qDebug().noquote() << line;

                if (csvOpened)
                {
                    csvOut << layerName << "," << id1 << "," << axStr << "," << ayStr << ","
                           << id2 << "," << bxStr << "," << byStr << "," << disStr << "\n";
                }
            }

            if (csvOpened)
            {
                csvFile.close();
                qDebug() << "结果已写入CSV:" << csvPath;
            }

            // 9. 清理
            tools::initsdk().vSDK_Delete_CALC_OBJTOOBJ_DIS_List(disList);
            tools::initsdk().vSDK_Delete_ShapeConter(shapeConter);
        }
    }
    else
    {
        qDebug() << "Gerber导入失败，错误码:" << result;
        return -1;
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
