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

    // 手动创建新层和重叠的图形，模拟重叠的情况
    tools::initsdk().vSDK_Board_DeleteLayer(BOARD_PTR, "Hello"); // 删除Board上名为hello的层
    int layerID = -1;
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
    int circle1Id = logic::Add_Circle(0, 0, 3, true, true, layerID, DcodeCount, DcodeTable_PTR);
    if(circle1Id > 0)
        qDebug() << "添加圆形1成功，ObjectID:" << circle1Id;
    else
        qDebug() << "添加圆形1失败，返回值:" << circle1Id;

    int circle2Id = logic::Add_Circle(0, 2, 3, true, true, layerID, DcodeCount, DcodeTable_PTR);
    if(circle2Id > 0)
        qDebug() << "添加圆形2成功，ObjectID:" << circle2Id;
    else
        qDebug() << "添加圆形2失败，返回值:" << circle2Id;

    // 保存层数据，确保添加的图形被写入
    if(tools::initsdk().vSDK_Board_SaveLayer(BOARD_PTR, layerID) == 1)
    {
        tools::initsdk().vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true);
        qDebug() << "保存层数据成功";
    }
    else
        qDebug() << "保存层数据失败";

    // 记录目标层的ID
    int targetLayerID_Hello = -1;

    // 获取BOARD中层的数量
    int LayerCount = -1;
    if (tools::initsdk().vSDK_Board_GetLayerListCount(BOARD_PTR, LayerCount) != 1){
        qDebug() << "获取BOARD中层的数量失败";
        return -1;
    }
    qDebug() << "BOARD中层的数量:" << LayerCount;

    // 遍历所有层，获取Hello层
    qDebug() << "开始遍历所有层，以获取Hello层";
    for(int j = 0; j < LayerCount; ++j)
    {
        // 获取层的指针
        void* targetLayer_PTR = nullptr;
        if(tools::initsdk().vSDK_Board_GetLayerByIndex(BOARD_PTR, j, targetLayer_PTR) != 1){
            qDebug() << "获取层指针失败";
            return -1;
        }
        // 获取层的名称
        char* targetLayerName = nullptr;
        tools::initsdk().vSDK_Layer_GetLayerName(targetLayer_PTR, targetLayerName);
        //qDebug() <<  "当前层的名称是" << targetLayerName;
        // 检查当前层是否为Target层
        if (QString(targetLayerName) == "Hello") 
        {
            if(tools::initsdk().vSDK_Layer_GetLayerID(targetLayer_PTR, targetLayerID_Hello) != 1){
                qDebug() << "获取Hello层ID失败";
                return -1;
            }
            qDebug() << "找到Hello层，ID:" << targetLayerID_Hello;
            break; // 找到后退出循环
        }
    }

    // 使用创建层时返回的layerID，确保与添加圆形时使用的ID一致
    qDebug() << "使用层ID:" << layerID << "(创建时返回)";
    
    // 加载层数据
    tools::initsdk().vSDK_Layer_LoadLayerByLayerID(BOARD_PTR, layerID);

    // 获取层上对象的数量
    int targetLayer_ObjectCount = -1;
    tools::initsdk().vSDK_Layer_GetLayerObjectCount(BOARD_PTR, layerID, targetLayer_ObjectCount);
    qDebug() << "targetLayer层上对象的数量:" << targetLayer_ObjectCount;    
    
    // 初始化ShapeConter指针,用于存储层上对象的信息
    void* targetLayer_ShapeConter1_PTR = nullptr, *targetLayer_ShapeConter2_PTR = nullptr;
    tools::initsdk().vSDK_CreateShapeConter(targetLayer_ShapeConter1_PTR);
    tools::initsdk().vSDK_CreateShapeConter(targetLayer_ShapeConter2_PTR);

    // targetLayer层上对象的图形数据存入ShapeConter中
    // 先将所有对象加入ShapeConter，然后从中筛选目标圆形
    void* tempShapeConter_PTR = nullptr;
    tools::initsdk().vSDK_CreateShapeConter(tempShapeConter_PTR);
    
    for(int i = 0; i < targetLayer_ObjectCount; ++i)
    {
        qDebug() << "将对象" << i << "加入临时ShapeConter...";
        int addResult = tools::initsdk().vSDK_Layer_GetLayerObjectToShapeConter(BOARD_PTR, 1, i + 1, layerID, i + 1, 0, tempShapeConter_PTR);
        qDebug() << "对象" << i << "加入临时ShapeConter结果:" << addResult;
    }
    
    // 获取临时ShapeConter中的Shape数量
    int tempShapeCount = 0;
    tools::initsdk().vSDK_ShapeConter_GetShapeCount(tempShapeConter_PTR, tempShapeCount);
    qDebug() << "临时ShapeConter中Shape数量:" << tempShapeCount;
    
    // 遍历临时ShapeConter，筛选目标圆形
    for(int i = 0; i < tempShapeCount; ++i)
    {
        void* shape_PTR = nullptr;
        int getResult = tools::initsdk().vSDK_ShapeConter_GetShapeByIndex(tempShapeConter_PTR, i, shape_PTR);
        qDebug() << "获取Shape" << i << "结果:" << getResult << "指针:" << shape_PTR;
        
        if(getResult != 1 || shape_PTR == nullptr) {
            qDebug() << "获取Shape失败，索引:" << i;
            continue;
        }
        
        // 尝试提取圆形数据
        double circleX = 0, circleY = 0, circleDiameter = 0;
        bool positiveNegative = false, filled = false;
        int isCircle = tools::initsdk().vSDK_Shape_GetShapeDataByCircle(shape_PTR, circleX, circleY, circleDiameter, positiveNegative, filled);
        qDebug() << "Shape" << i << "圆形判断结果:" << isCircle << "圆心(" << circleX << "," << circleY << ") 直径:" << circleDiameter;
        
        if(isCircle == 1 && circleX == 0 && circleY == 0 && circleDiameter == 3) {
            qDebug() << "Shape" << i << "是目标圆形1，加入ShapeConter1";
            // 将Shape加入ShapeConter1，ID使用i+1
            tools::initsdk().vSDK_ShapeConter_AddShape(targetLayer_ShapeConter1_PTR, i + 1, shape_PTR);
        }
        else if (isCircle == 1 && circleX == 0 && circleY == 2 && circleDiameter == 3) {
            qDebug() << "Shape" << i << "是目标圆形2，加入ShapeConter2";
            // 将Shape加入ShapeConter2，ID使用i+1
            tools::initsdk().vSDK_ShapeConter_AddShape(targetLayer_ShapeConter2_PTR, i + 1, shape_PTR);
        }
        else {
            qDebug() << "Shape" << i << "不是目标圆形，跳过";
        }
    }
    
    // 新建CustomLayer层，将裁剪完毕的图形加入CustomLayer层
    tools::initsdk().vSDK_Board_DeleteLayer(BOARD_PTR, "CustomLayer"); 
    layerID = -1;
    if (tools::board_createLayer(BOARD_PTR, layerID, "CustomLayer") == 1) // 在board上创建名为CustomLayer的层，并给layerID赋值
    qDebug() << "创建新层成功";

    // 图形裁剪
    void* ShapeCutConter_Result_PTR = nullptr;
    tools::initsdk().vSDK_CreateShapeConter(ShapeCutConter_Result_PTR);
    tools::initsdk().vSDK_ShapeConter_GetCUT(targetLayer_ShapeConter1_PTR, targetLayer_ShapeConter2_PTR, ShapeCutConter_Result_PTR);
    // 获取裁剪结果的数量
    int ShapeCut_Result_Num = -1;
    tools::initsdk().vSDK_ShapeConter_GetShapeCount(ShapeCutConter_Result_PTR, ShapeCut_Result_Num);
    qDebug() << "裁剪结果的数量:" << ShapeCut_Result_Num;

    // 获取CustomLayer层的D码表（用于添加Circle）
    int customDcodeCount = 0;
    void* customDcodeTable = nullptr;
    tools::initsdk().vSDK_Layer_GetDcodeCountByLayerId(BOARD_PTR, layerID, customDcodeCount, customDcodeTable);

    // 遍历Shape数量，获取每一个Shape
    for(int i = 0; i < ShapeCut_Result_Num; ++i)
    {
        void* Shape_PTR = nullptr;
        // 获取Shape指针
        tools::initsdk().vSDK_ShapeConter_GetShapeByIndex(ShapeCutConter_Result_PTR, i, Shape_PTR);
        // 添加解析Shape的代码
        char* ShapeType = nullptr;
        tools::initsdk().vSDK_Shape_GetShapeType(Shape_PTR, ShapeType);
        qDebug() << "当前Shape的类型是" << ShapeType;

        // 解析Shape类型然后根据不同类型绘制图像; 并加入CustomLayer层
        int customLayerObjectId = -1;
        if (QString(ShapeType) == "Circle")
        {
            double circleX = 0, circleY = 0, circleDiameter = 0;
            bool circlePositiveNegative = false, circleFilled = false;
            int getResult = tools::initsdk().vSDK_Shape_GetShapeDataByCircle(Shape_PTR, circleX, circleY, circleDiameter, circlePositiveNegative, circleFilled);
            if(getResult == 1) {
                qDebug() << "解析到圆形: 圆心(" << circleX << "," << circleY << ") 直径:" << circleDiameter;
                int circleId = Add_Circle(circleX, circleY, circleDiameter, circleFilled, circlePositiveNegative, layerID, customDcodeCount, customDcodeTable);
                if(circleId > 0)
                    qDebug() << "添加圆形到CustomLayer成功，ObjectID:" << circleId;
                else
                    qDebug() << "添加圆形到CustomLayer失败，返回值:" << circleId;
            } else {
                qDebug() << "获取圆形数据失败";
            }
        }
        else if (QString(ShapeType) == "Line")
        {
            double startX = 0, startY = 0, endX = 0, endY = 0, lineLength = 0, lineWidth = 0;
            bool isRectangle = false, linePositiveNegative = false, lineFilled = false;
            int getResult = tools::initsdk().vSDK_Shape_GetShapeDataByLine(Shape_PTR, startX, startY, endX, endY, lineLength, lineWidth, isRectangle, linePositiveNegative, lineFilled);
            if(getResult == 1) {
                qDebug() << "解析到直线: 起点(" << startX << "," << startY << ") 终点(" << endX << "," << endY << ") 线宽:" << lineWidth;
            } else {
                qDebug() << "获取直线数据失败(可能为裁剪生成的特殊图形), 但仍尝试直接添加";
            }
            int addResult = tools::initsdk().vSDK_Layer_AddShapeByLine(BOARD_PTR, layerID, 0, Shape_PTR, customLayerObjectId);
            if(addResult == 1)
                qDebug() << "添加Line到CustomLayer成功，ObjectID:" << customLayerObjectId;
            else
                qDebug() << "添加Line到CustomLayer失败，返回值:" << addResult;
        }
        else if (QString(ShapeType) == "ContinuousLine")
        {
            void* arcOrPoints = nullptr;
            int count = 0;
            double lineLength = 0, lineWidth = 0;
            bool isRectangle = false, clPositiveNegative = false, clFilled = false;
            int getResult = tools::initsdk().vSDK_Shape_GetArcOrPointsByContinuousLine(Shape_PTR, arcOrPoints, count, lineLength, lineWidth, isRectangle, clPositiveNegative, clFilled);
            if(getResult == 1) {
                qDebug() << "解析到连续线: 弧段数:" << count << "线宽:" << lineWidth;
            } else {
                qDebug() << "获取连续线数据失败(可能为裁剪生成的特殊图形), 但仍尝试直接添加";
            }
            int addResult = tools::initsdk().vSDK_Layer_AddShapeByContinuousLine(BOARD_PTR, layerID, 0, Shape_PTR, customLayerObjectId);
            if(addResult == 1)
                qDebug() << "添加ContinuousLine到CustomLayer成功，ObjectID:" << customLayerObjectId;
            else
                qDebug() << "添加ContinuousLine到CustomLayer失败，返回值:" << addResult;
        }
        else if (QString(ShapeType) == "Polygon")
        {
            void* arcOrPoints = nullptr;
            int count = 0;
            bool polyPositiveNegative = false, polyFilled = false;
            int getResult = tools::initsdk().vSDK_Shape_GetArcOrPointsByPolygon(Shape_PTR, arcOrPoints, count, polyPositiveNegative, polyFilled);
            if(getResult == 1) {
                qDebug() << "解析到多边形: 弧段数:" << count << "正片:" << polyPositiveNegative << "填充:" << polyFilled;
            } else {
                qDebug() << "获取多边形数据失败(可能为裁剪生成的特殊多边形), 但仍尝试直接添加";
            }
            int addResult = tools::initsdk().vSDK_Layer_AddShapeByPolygon(BOARD_PTR, layerID, 0, nullptr, Shape_PTR, customLayerObjectId);
            if(addResult == 1)
                qDebug() << "添加Polygon到CustomLayer成功，ObjectID:" << customLayerObjectId;
            else
                qDebug() << "添加Polygon到CustomLayer失败，返回值:" << addResult;
        }
        else
        {
            qDebug() << "暂不支持的Shape类型:" << ShapeType;
        }
        // Shape指针清理
        tools::initsdk().vSDK_Shape_DestroyShape(Shape_PTR);
    }

    qDebug() << "计算完毕.释放内存";

    // 保存CustomLayer层数据，确保添加的图形被写入
    if(tools::initsdk().vSDK_Board_SaveLayer(BOARD_PTR, layerID) == 1)
    {
        tools::initsdk().vSDK_Board_UpdateLayerConfigFile(PCB_PTR, true);
        qDebug() << "保存CustomLayer层数据成功";
    }
    else
        qDebug() << "保存CustomLayer层数据失败";

    // 注意：先释放目标ShapeConter，最后释放临时ShapeConter（因为目标ShapeConter中的Shape指针来自临时ShapeConter）
    tools::initsdk().vSDK_Delete_ShapeConter(targetLayer_ShapeConter1_PTR);
    tools::initsdk().vSDK_Delete_ShapeConter(targetLayer_ShapeConter2_PTR);
    tools::initsdk().vSDK_Delete_ShapeConter(ShapeCutConter_Result_PTR);
    tools::initsdk().vSDK_Delete_ShapeConter(tempShapeConter_PTR);
    return 0;
}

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
        qDebug() << "[Add_Circle] 创建新D码，名称:" << DcodeNametemp << "层ID:" << layerId;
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
    } else 
    {
        /* D码表不为空,获取此圆形图形是否已经存在对应的D码
        * 参数依次为:D码表指针,圆心X轴坐标,圆心Y轴指针,圆形直径,D码ID
        */
        int findResult = tools::initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, 0, 0, circleDiameter, DcodeID);
        if(findResult == 1 && DcodeID > 0) {
            qDebug() << "[Add_Circle] 找到已有D码，DcodeID:" << DcodeID;
        } else {
            qDebug() << "[Add_Circle] 未找到对应D码，创建新D码，findResult:" << findResult << "DcodeID:" << DcodeID;
            // 若不存在对应的D码，生成新的D码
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
    
    qDebug() << "[Add_Circle] DcodeID=" << DcodeID << "准备添加到层" << layerId;
    
    /* 根据D码向层上添加图形
    * 参数依次为:Board指针,层ID,NetID,镜像操作(0--不镜像,1--上下镜像,2--左右镜像),
    * 旋转角度,D码ID,图形是正片还是负片(true为正片),图形添加位置X轴坐标,
    * 图形添加位置Y轴坐标,新增图形的ObjectID
    */
    int addResult = tools::initsdk().vSDK_Layer_AddShapeByDcode(BOARD_PTR, layerId, 0, 0,
                                  0, DcodeID, circlePositiveNegative, circleX,
                                  circleY, layerObjectId);
    qDebug() << "[Add_Circle] vSDK_Layer_AddShapeByDcode返回:" << addResult << "layerObjectId:" << layerObjectId;
    
    // 销毁圆形shape
    tools::initsdk().vSDK_Shape_DestroyShape(circleShape);
    // 返回新增图形的ObjectID
    return layerObjectId;
}