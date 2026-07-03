#include "toolraattri.h"
#include <QApplication>
#include <QDebug>
#include <QFile>
#include "cmath"
#include "QtMath"

#define PI 3.14

#define eps  1e-100
#define def_Arc_Step       0.1016
#define ARC_TO_POL_4AGL    (M_PI / 4)
#define ARC_TO_POL_8AGL    (M_PI / 8)
#define ARC_TO_POL_18AGL   (M_PI / 18)
#define ARC_TO_POL_24AGL   (M_PI / 24)
#define ARC_TO_POL_30AGL   (M_PI / 30)
#define ARC_TO_POL_36AGL   (M_PI / 36)
#define ARC_TO_POL_48AGL   (M_PI / 48)
#define ARC_TO_POL_60AGL   (M_PI / 60)
#define ARC_TO_POL_72AGL   (M_PI / 72)
#define ARC_TO_POL_90AGL   (M_PI / 90)
#define ARC_TO_POL_180AGL  (M_PI / 180)
#define ARC_TO_POL_360AGL  (M_PI / 360)

toolraattri::toolraattri() {}

void toolraattri::Log_Info(std::string info)
{
    QString qCurrentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    std::string strLogInfo = qCurrentTime.toStdString() + " " + info;
    printf("%s\n", strLogInfo.c_str());
}
bool toolraattri::checkDouble(double a, double b, double epsilon)
{
    return fabs(a - b) < epsilon;
}
double toolraattri::preciseRound(double value, int precision)
{
    double factor = pow(10.0, precision); // 根据所需的精度，将value乘以10的precision次方
    double roundedValue = round(value * factor); // 使用round进行四舍五入
    return roundedValue / factor; // 除以相同的因子以恢复原始比例
}
bool toolraattri::CheckStrIncludeKeyword(const std::string &str, const std::vector<std::string> &keywords) {
    // 使用 std::find_if 遍历 keywords，并检查每个关键字是否在 str 中
    // std::string::find() 方法返回子字符串在字符串中首次出现的位置（如果找到的话），
    // 如果未找到则返回 std::string::npos
    auto is_keyword_found = [&str](const std::string& keyword) {
        return str.find(keyword) != std::string::npos;
    };
    return std::find_if(keywords.begin(), keywords.end(), is_keyword_found) != keywords.end();
}

int toolraattri::init_getBoardLayercount(void*& Board, int &layercount/* int& ilayerid, char* name, int layerType, int layerSide*/)
{
    QString exepath = QApplication::applicationDirPath();
    int isInit=initsdk().vSDK_Init(exepath.toStdString().c_str());
    if (isInit != 1){
        return -1;
    }
    int result;
    void* Job=nullptr;
    if(true){
        result=initsdk().vSDK_GetCurrentJob(Job); // Job
    }else{ // 打开Job(自定义路径)
        QString JobPath="C:/VayoPro/Vayo CAM365/Data/sample.vayo/sample.job";
        result=initsdk().vSDK_OpenJob(JobPath.toStdString().c_str(),Job);
    }
    if (result != 1){
        return -1;
    }
    //获取PCB列表
    void* Pcb=nullptr;
    int PcbCount=0;
    result = initsdk().vSDK_Job_GetCurrentPcb(Job, Pcb); // Pcb(成功返回1)
    if (result != 1){
        return -1;
    }
    char* basePcbName;
    char* PcbName;
    result = initsdk().vSDK_Pcb_GetPcbName(Pcb,PcbName);
    if (result != 1){
        return -1;
    }
    // void* Board=nullptr;
    result = initsdk().vSDK_Pcb_GetBoard(Pcb, Board); // Board
    if (result != 1){
        return -1;
    }
    result = initsdk().vSDK_Board_GetLayerListCount(Board, layercount); // layercount
    return result;
}
int toolraattri::init_getBoardLayercount(void*& Board, void *&Job, void *&Pcb, int &layercount/* int& ilayerid, char* name, int layerType, int layerSide*/)
{
    QString exepath=QApplication::applicationDirPath();
    int isInit=initsdk().vSDK_Init(exepath.toStdString().c_str());
    if (isInit != 1){
        return -1;
    }
    int result;
    // void* Job=nullptr;
    if(true){
        result=initsdk().vSDK_GetCurrentJob(Job); // Job
    }else{ // 打开Job(自定义路径)
        QString JobPath="C:/VayoPro/Vayo CAM365/Data/sample.vayo/sample.job";
        result=initsdk().vSDK_OpenJob(JobPath.toStdString().c_str(),Job);
    }
    if (result != 1){
        return -1;
    }
    //获取PCB列表
    // void* Pcb=nullptr;
    int PcbCount=0;
    result  =initsdk().vSDK_Job_GetCurrentPcb(Job, Pcb); // Pcb(成功返回1)
    if (result != 1){
        return -1;
    }
    char* basePcbName;
    char* PcbName;
    result = initsdk().vSDK_Pcb_GetPcbName(Pcb,PcbName);
    if (result != 1){
        return -1;
    }
    // void* Board=nullptr;
    result = initsdk().vSDK_Pcb_GetBoard(Pcb, Board); // Board
    if (result != 1){
        return -1;
    }
    result = initsdk().vSDK_Board_GetLayerListCount(Board, layercount); // layercount
    return result;
}

int toolraattri::type_getLayeridName(void*& Board, int layercount, int &ilayerid, char *name, int layerType)
{
    for (int i = 0; i < layercount; ++i){
        void* layer=nullptr;
        int result = -1;
        result= initsdk().vSDK_Board_GetLayerByIndex(Board, i, layer);
        if (result != 1){
            return -1;
        }
        int type = -1;
        result = initsdk().vSDK_Layer_GetLayerType(layer, type);
        if (result != 1){
            return -1;
        }
        if (type == layerType){ // 层类型(参考层side和type的int对照关系笔记)
            result = initsdk().vSDK_Layer_GetLayerName(layer, name);
            if (result != 1){
                return -1;
            }
            result = initsdk().vSDK_Layer_GetLayerID(layer, ilayerid);
            if (result != 1){
                return -1;
            }
            return 1;
        }
    }
    return 1;
}

int toolraattri::layer_getLayerid(void *Board, void *layer, int &layerid)
{
    initsdk().vSDK_Layer_GetLayerID(layer, layerid);
    initsdk().vSDK_Board_SaveLayer(Board, layerid); // 中间不存在增加删除操作就不需要重新调用
    initsdk().vSDK_Board_FreeMemoryLayer(Board, layerid, 1);
    initsdk().vSDK_Board_ReLoadLayer(Board, layerid, 1);
}

int toolraattri::layerid_getObjCount(void* Board, int layerid, int& iObjCount)
{
    initsdk().vSDK_Layer_LoadLayerByLayerID(Board, layerid); // 加载层数据
    int result = initsdk().vSDK_Layer_GetLayerObjectCount(Board, layerid, iObjCount); // iObjCount(成功返回1)
    return result;
}
int toolraattri::layerid_getLayerGraphicObj(void* Board, int &LayerID, int StartCount,  void *ShapeConter)
{
    int iCount = -1;
    initsdk().vSDK_Board_SaveLayer(Board, LayerID);
    initsdk().vSDK_Board_FreeMemoryLayer(Board, LayerID, 1);
    initsdk().vSDK_Board_ReLoadLayer(Board, LayerID, 1);
    toolraattri::layerid_getObjCount(Board, LayerID, iCount);
    for(int i = 0; i < iCount; ++i) {
        int iObjid = i + 1;
        initsdk().vSDK_Layer_GetLayerObjectToShapeConter(Board, 1, StartCount + iObjid, LayerID, iObjid, 0, ShapeConter);
    }
    return iCount;
}
int toolraattri::layerid_getAnyLayerGraphicObj(void* Board, int &LayerID, int StartCount,  void *ShapeConter)
{
    int iCount = -1;
    toolraattri::layerid_getObjCount(Board, LayerID, iCount);
    for(int i = 0; i < iCount; ++i) {
        int iObjid = i + 1, Mirror = 0;
        double Angle=0;
        int DcodeId = -1;
        void* shape = nullptr;
        char* ShapeType = nullptr;
        initsdk().vSDK_Layer_GetLayerObjectShapeByIndex(Board, LayerID, i, 0, Mirror, Angle, DcodeId, shape);
        initsdk().vSDK_Shape_GetShapeType(shape, ShapeType);
        if(strcmp(ShapeType, "Line") == 0){
            double StartX = 0, StartY = 0, EndX = 0, EndY = 0, LineLength = 0, LineWidth = 0;
            bool IsRectangle = false, PositiveNegative = true, Filled = true;
            initsdk().vSDK_Shape_GetShapeDataByLine(shape, StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
            dWidthLineToPloygon(ShapeConter, StartCount + iObjid, StartX, StartY,
                                EndX, EndY, LineWidth);
        }else{
            initsdk().vSDK_Layer_GetLayerObjectToShapeConter(Board, 1, StartCount + iObjid, LayerID, iObjid, 0, ShapeConter);
        }
    }
    return iCount;
}
int toolraattri::layerid_addShape(void *Board, int layerid, void* Shape, int shapeIndex, DrawingData::DShapeGroup &dShapeGroup, int& layerObjectId, bool bringDcode, double X, double Y)
{
    int result = -1;
    DrawingData::DShapePoints &vecShape = dShapeGroup.vecShapes[0];
    int DcodeCount = -1;
    void* DcodeTable = nullptr;
    result = initsdk().vSDK_Layer_GetDcodeCountByLayerId(Board, layerid, DcodeCount, DcodeTable);
    char *sShapeType;
    void *data = Shape;
    result = initsdk().vSDK_Shape_GetShapeType(data, sShapeType);
    if(dShapeGroup.nShapeType == 1) {
        // vSDK.vSDK_ShapeConter_GetConour
        QString str = QString::number(shapeIndex);
        void* DCode = nullptr;
        int DcodeID = -1;
        double X = 0, Y = 0;
        double Diameter = 0;
        bool Filled = true;
        bool PositiveNegative = true;
        if (DcodeCount == 0) {
            QString DcodeNametemp = str;
            QByteArray temp = DcodeNametemp.toUtf8();
            char* DcodeName = temp.data();
            void *outShape = nullptr;
            result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
            initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
        }else {
            result = initsdk().vSDK_Shape_GetShapeDataByCircle(data, X, Y, Diameter, PositiveNegative, Filled);
            initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, 0, 0, Diameter, DcodeID);
            if (DcodeID >= 0) {
            } else {
                QString DcodeNametemp = "Circle" + QString::number(Diameter) + str;
                QByteArray temp = DcodeNametemp.toUtf8();
                char* DcodeName = temp.data();
                result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, "1", DCode);

                void *outShape = nullptr;
                initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
                result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
                result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
            }
        }
        result = initsdk().vSDK_Layer_AddShapeByDcode(Board, layerid, 0, 0, 0, DcodeID,
                                                      PositiveNegative, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y, layerObjectId);
        qDebug() << vecShape.vecPoints[0].x << vecShape.vecPoints[0].y << Diameter;
    }
    else if(dShapeGroup.nShapeType == 2){ // 矩形
        QString str = QString::number(shapeIndex);
        void* DCode = nullptr;
        int DcodeID = -1;
        double CenterX = 0;
        double CenterY = 0;
        double Length = 0;
        double Width = 0;
        bool PositiveNegative = true;
        bool Filled = true;
        if (DcodeCount == 0) {
            QString DcodeNametemp = str;
            QByteArray temp = DcodeNametemp.toUtf8();
            char* DcodeName = temp.data();
            result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
            void *outShape = nullptr;
            initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
        }
        result = initsdk().vSDK_Shape_GetShapeDataByRectangle(data, CenterX, CenterY, Length, Width, PositiveNegative, Filled);
        initsdk().vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable, 0, 0, Length, Width, DcodeID);
        if (DcodeID >= 0) {
        } else {
            QString DcodeNametemp = "Rectangle" + QString::number(CenterX) + QString::number(CenterY) + QString::number(Length) + QString::number(Width) +
                                    str;
            QByteArray temp = DcodeNametemp.toUtf8();
            char* DcodeName = temp.data();
            result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);

            void *outShape = nullptr;
            initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
            result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
        }
        result = initsdk().vSDK_Layer_AddShapeByDcode(Board, layerid, 0, 0, 0, DcodeID,
                                                      PositiveNegative, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y,/* 0, 0,*/ layerObjectId);
    }
    else if(dShapeGroup.nShapeType == 24){ // 线
        result = initsdk().vSDK_Layer_AddShapeByLine(Board, layerid, 0, Shape, layerObjectId);
    }
    else if(dShapeGroup.nShapeType == 14){ // Arc
        double CenterX = 0, CenterY = 0, Radius = 0;
        double StartAngle= 0, AngleRotate = 0, LineLength = 0, LineWidth = 0;
        bool IsRectangle = false, PositiveNegative = true, Filled = true;
        void* Shape = nullptr;
        result = initsdk().vSDK_Shape_CreateShapeByArc(CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled, Shape);
        if(checkDouble(AngleRotate, 2* PI)){
            QString str = QString::number(shapeIndex);
            void* DCode = nullptr;
            int DcodeID = -1;
            double X = 0, Y = 0;
            double Diameter = 0;
            bool Filled = true;
            bool PositiveNegative = true;
            if (DcodeCount == 0) {
                QString DcodeNametemp = str;
                QByteArray temp = DcodeNametemp.toUtf8();
                char* DcodeName = temp.data();
                void *outShape = nullptr;
                result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
                initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
                result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
                result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
            }else {
                result = initsdk().vSDK_Shape_GetShapeDataByCircle(data, X, Y, Diameter, PositiveNegative, Filled);
                initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, 0, 0, Diameter, DcodeID);
                if (DcodeID >= 0) {
                } else {
                    QString DcodeNametemp = "Circle" + QString::number(Diameter) + str;
                    QByteArray temp = DcodeNametemp.toUtf8();
                    char* DcodeName = temp.data();
                    result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);

                    void *outShape = nullptr;
                    initsdk().vSDK_Shape_Transform(Shape, 0, 0, - vecShape.vecPoints[0].x, - vecShape.vecPoints[0].y, outShape);
                    result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, outShape);
                    result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
                }
            }
            result = initsdk().vSDK_Layer_AddShapeByDcode(Board, layerid, 0, 0, 0, DcodeID,
                                                          PositiveNegative, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y, layerObjectId);
        }
        else{
        }
    }
    else if(dShapeGroup.nShapeType == 16){ // 多边形
        result = initsdk().vSDK_Layer_AddShapeByPolygon(Board, layerid, 0, nullptr, Shape, layerObjectId);
    }
    else if(dShapeGroup.nShapeType == 48){ // 连续的线
        result = initsdk().vSDK_Layer_AddShapeByContinuousLine(Board, layerid, 0, Shape, layerObjectId);
    }
    else{
        return -1;
    }
    return 1;
}
int toolraattri::layerid_addShapeCounter(void* Board, int ilayerid, void* shapeCounter)
{
    int num = 0, num1 = 0, num2 = 0, ShapeCount = -1;
    int result = initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter, ShapeCount);
    for (int i = 0; i < ShapeCount; ++i) {
        void* shape = nullptr;
        char* sShapeType = nullptr;
        DrawingData::DShapeGroup dShapeGroup;
        bool isPositiveNegative = true, isFull = true;
        result = initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        result = initsdk().vSDK_Shape_GetShapeType(shape, sShapeType); // sShapeType
        result = shape_type_data(shape, sShapeType, dShapeGroup, isPositiveNegative, isFull);
        int layerObjectId = -1;
        bool bringDcode = false;
        double X = 0, Y = 0;
        layerid_addShape(Board, ilayerid, shape, i, dShapeGroup, layerObjectId, bringDcode, X, Y);
    }
}
int toolraattri::layerid_addDCode(void *Board, int ilayerid, void* shapeCounter)
{
    int result = -1;
    int DcodeCount = -1;
    void* DcodeTable = nullptr;
    result = initsdk().vSDK_Layer_GetDcodeCountByLayerId(Board, ilayerid, DcodeCount, DcodeTable);
    void* DCode = nullptr;
    int DcodeID = -1;
    int shapeCount;
    initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter, shapeCount);

    for(int i = 0; i < shapeCount; ++i){
        void *shape = nullptr;
        initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        QString str = "Data" + QString::number(i);
        if (DcodeCount == 0) {
            QString DcodeNametemp = str;
            QByteArray temp = DcodeNametemp.toUtf8();
            char* DcodeName = temp.data();
            result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
            result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, shape);
            result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
        } else {
            int result;
            char *sShapeType;
            void *data = shape;
            result = initsdk().vSDK_Shape_GetShapeType(data, sShapeType);
            if(strcmp(sShapeType, "Circle") == 0)
            {
                qDebug()<<"addCircle";
                double X = 0, Y = 0;
                double Diameter = 0;
                bool PositiveNegative = true;
                bool Filled = true;
                result = initsdk().vSDK_Shape_GetShapeDataByCircle(data, X , Y, Diameter, PositiveNegative, Filled);
                initsdk().vSDK_DcodeTable_FindRoundDcodeIDBySize(DcodeTable, X, Y, Diameter, DcodeID);
                if (DcodeID >= 0) {

                } else {
                    QString DcodeNametemp = "Circle" + QString::number(Diameter) + str;
                    QByteArray temp = DcodeNametemp.toUtf8();
                    char* DcodeName = temp.data();
                    result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
                    result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, shape);
                    result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
                }
            } else if(strcmp(sShapeType, "Rectangle") == 0)
            {
                double CenterX = 0;
                double CenterY = 0;
                double Length = 0;
                double Width = 0;
                bool PositiveNegative = true;
                bool Filled = true;
                result = initsdk().vSDK_Shape_GetShapeDataByRectangle(data, CenterX, CenterY, Length, Width, PositiveNegative, Filled);
                initsdk().vSDK_DcodeTable_FindRectangleDcodeIDBySize(DcodeTable, CenterX, CenterY, Length, Width, DcodeID);
                if (DcodeID >= 0) {

                } else {
                    QString DcodeNametemp = "Rectangle" + QString::number(CenterX) + QString::number(CenterY) + QString::number(Length) + QString::number(Width) +
                                            str;
                    QByteArray temp = DcodeNametemp.toUtf8();
                    char* DcodeName = temp.data();
                    result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
                    result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, shape);
                    result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
                }
            } else if(strcmp(sShapeType, "Line") == 0)
            {
                double StartX = 0, StartY = 0, EndX = 0, EndY = 0;
                double LineLength = 0, LineWidth = 0;
                bool IsRectangle = false;
                bool PositiveNegative = true;
                bool Filled = true;
                result = initsdk().vSDK_Shape_GetShapeDataByLine(data,StartX,  StartY,  EndX,  EndY,  LineLength,  LineWidth,  IsRectangle,  PositiveNegative,  Filled);
                initsdk().vSDK_DcodeTable_FindLineDcodeIDBySize(DcodeTable, StartX,  StartY,  EndX,  EndY,  LineWidth, DcodeID);
                if (DcodeID >= 0) {

                } else {
                    QString DcodeNametemp = "Line" + QString::number(StartX) + QString::number(StartY) +
                                            QString::number(EndX) + QString::number(EndY) + QString::number(LineWidth) +
                                            str;
                    QByteArray temp = DcodeNametemp.toUtf8();
                    char* DcodeName = temp.data();
                    result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
                    result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, shape);
                    result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
                }
            } else if(strcmp(sShapeType, "Polygon") == 0)
            {
                void* ArcOrPoint = nullptr;
                int Count = -1;
                bool PositiveNegative = true;
                bool Filled = true;
                initsdk().vSDK_Shape_CreateArcOrPoints(ArcOrPoint);
                result = initsdk().vSDK_Shape_GetArcOrPointsByPolygon(data,  ArcOrPoint,  Count,  PositiveNegative,  Filled);
                initsdk().vSDK_DcodeTable_FindPolygonDcodeIDBySize(DcodeTable, ArcOrPoint, Count, DcodeID);
                if (DcodeID >= 0) {

                } else {
                    QString DcodeNametemp = "Line" + QString::number(Count) +
                                            str;
                    QByteArray temp = DcodeNametemp.toUtf8();
                    char* DcodeName = temp.data();
                    result = initsdk().vSDK_Dcode_CreateDcode(DcodeTable, DcodeName, DcodeName, DCode);
                    result = initsdk().vSDK_Dcode_AddDcodeShape(DcodeTable, DCode, shape);
                    result = initsdk().vSDK_Dcode_AddDcodeEnd(DcodeTable, DCode, DcodeID);
                }
                initsdk().vSDK_Shape_DestroyArcOrPoints(ArcOrPoint);
            }
        }
        initsdk().vSDK_Shape_DestroyShape(shape);
    }
}

int toolraattri::layerid_changeObjectShape(void* Board, int ilayerid, std::vector<DrawingData::TChangeStencilShape> &redoTopChangeStencilShape_Lists)
{
    // std::vector<TChangeStencilShape> &redoTopChangeStencilShape_Lists = redoChangeStencilShape_List._redoTopChangeStencilShape_Lists;
    int iObjid = -1;
    void *PCBChangeObjectShapeDatas = nullptr;
    initsdk().vSDK_Layer_CreatePCBChangeObjectShapeDatas(PCBChangeObjectShapeDatas);
    for(int i = 0; i < redoTopChangeStencilShape_Lists.size(); ++i) {
        DrawingData::TChangeStencilShape &sub_ChangeStencilShape = redoTopChangeStencilShape_Lists[i];
        iObjid = sub_ChangeStencilShape.objid;
        for (int j = 0; j < sub_ChangeStencilShape.Shape_List.size(); ++j) {
            initsdk().vSDK_Layer_SetPCBChangeObjectShapeDatas(PCBChangeObjectShapeDatas, iObjid, sub_ChangeStencilShape.Shape_List.at(j));
        }
    }
    int PCBChangeObjectShapeDataCount = -1;
    initsdk().vSDK_Layer_GetPCBChangeObjectShapeDatasCount(PCBChangeObjectShapeDatas, PCBChangeObjectShapeDataCount);
    initsdk().vSDK_Layer_ChangeLayerSelectobjsByShapeDatas(Board, ilayerid, PCBChangeObjectShapeDatas, PCBChangeObjectShapeDataCount);
    // vSDK.vSDK_Display_ReloadLayer(iSALayerID, true);
    initsdk().vSDK_Layer_DestroyPCBChangeObjectShapeDatas(PCBChangeObjectShapeDatas);
}

int toolraattri::board_createLayer(void* Board, int& ilayerid, QString layername) // 缺少层管理的刷新按钮(新生成层不显示,勾选其他层后显示)
{
    //测试代码增加层
    int result = -1;
    QByteArray ba = layername.toUtf8();
    char* tempcstr = ba.data();
    void* layer=nullptr;
    result = initsdk().vSDK_Board_GetLayerByName(Board, tempcstr, layer);
    char* _layername;
    if (layer != nullptr){
        result = initsdk().vSDK_Layer_GetLayerName(layer, _layername);
        // QMessageBox::information(nullptr, // 父窗口，这里传递 nullptr 表示没有父窗口
        //                          "Information", // 对话框的标题
        //                          QString::fromUtf8(_layername)+"存在", // 显示的文本
        //                          QMessageBox::Ok); // 确认按钮
        result = initsdk().vSDK_Board_DeleteLayer(Board, tempcstr);
    }
    result = initsdk().vSDK_Board_AddLayer(Board, tempcstr, layer);
    // QMessageBox::information(nullptr, // 父窗口，这里传递 nullptr 表示没有父窗口
    //                          "Information", // 对话框的标题
    //                          QString::number(result), // 显示的文本
    //                          QMessageBox::Ok); // 确认按钮
    result = initsdk().vSDK_Layer_GetLayerName(layer,_layername);
    result = initsdk().vSDK_Layer_GetLayerID(layer,ilayerid);
    return result;
}

int toolraattri::shape_type_data(void* shape, char* sShapeType, DrawingData::DShapeGroup& dShapeGroup, bool& isPositiveNegative, bool& isFull)
{
    if(strcmp(sShapeType, "Circle") == 0){ // nShapeType = 1
        double X = 0, Y = 0;
        double Diameter = 0;
        bool PositiveNegative = true;
        bool Filled = true;
        int result = initsdk().vSDK_Shape_GetShapeDataByCircle(shape, X, Y, Diameter, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 1; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DArcPoint dArcPoint; dArcPoint.x = X; dArcPoint.y = Y; dArcPoint.radius = Diameter * 0.5;
        DrawingData::DShapePoints dShapePoints; dShapePoints.vecPoints.push_back(dArcPoint);
        dShapeGroup.vecShapes.push_back(dShapePoints);
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        return result;
    }
    else if(strcmp(sShapeType, "Rectangle") == 0){ // nShapeType = 2
        double CenterX = 0;
        double CenterY = 0;
        double Length = 0;
        double Width = 0;
        bool PositiveNegative = true;
        bool Filled = true;
        int result = initsdk().vSDK_Shape_GetShapeDataByRectangle(shape, CenterX, CenterY, Length, Width, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 2; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DArcPoint dArcPoint; dArcPoint.x = CenterX; dArcPoint.y = CenterY;
        DrawingData::DShapePoints dShapePoints; dShapePoints.vecPoints.push_back(dArcPoint); dShapePoints.length = Length; dShapePoints.width = Width;
        dShapeGroup.vecShapes.push_back(dShapePoints);
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        return result;
    }
    else if (strcmp(sShapeType, "Line") == 0){ // nShapeType = 24
        double StartX = 0, StartY = 0, EndX = 0, EndY = 0;
        double LineLength = 0, LineWidth = 0;
        bool IsRectangle = false, PositiveNegative = true, Filled = true;
        int result = initsdk().vSDK_Shape_GetShapeDataByLine(shape, StartX, StartY, EndX, EndY, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 24; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DArcPoint dStartPoint; dStartPoint.x = StartX; dStartPoint.y = StartY; DrawingData::DArcPoint endPoint; endPoint.x = EndX; endPoint.y = EndY;
        DrawingData::DShapePoints dShapePoints; dShapePoints.vecPoints.push_back(dStartPoint); dShapePoints.vecPoints.push_back(endPoint);
        dShapePoints.length = LineLength; dShapePoints.width = LineWidth; dShapePoints.isRectangle = IsRectangle;
        dShapeGroup.vecShapes.push_back(dShapePoints);
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        return result;
    }
    else if (strcmp(sShapeType, "Arc") == 0){ // nShapeType = 14
        double CenterX = 0, CenterY = 0, Radius = 0;
        double StartAngle= 0, AngleRotate = 0, LineLength = 0, LineWidth = 0;
        bool IsRectangle = false, PositiveNegative = true, Filled = true;
        int result = initsdk().vSDK_Shape_GetShapeDataByArc(shape, CenterX, CenterY, Radius, StartAngle, AngleRotate, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 14; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DArcPoint dArcPoint; dArcPoint.x = CenterX; dArcPoint.y = CenterY; dArcPoint.radius = Radius; dArcPoint.angleStart = StartAngle; dArcPoint.angle_Rot = AngleRotate;
        DrawingData::DShapePoints dShapePoints; dShapePoints.vecPoints.push_back(dArcPoint); dShapePoints.length = LineLength; dShapePoints.width = LineWidth; dShapePoints.isRectangle = IsRectangle;
        dShapeGroup.vecShapes.push_back(dShapePoints);
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        return result;
    }
    else if (strcmp(sShapeType, "Polygon") == 0){ // nShapeType = 16
        void *ArcOrPoint = nullptr;
        int Count = -1;
        bool PositiveNegative = true;
        bool Filled = true;
        int result = initsdk().vSDK_Shape_GetArcOrPointsByPolygon(shape, ArcOrPoint, Count, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 16; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DShapePoints dShapePoints; dShapePoints.arcOrPoint = ArcOrPoint; dShapePoints.count = Count;
        std::vector<DrawingData::DArcPoint> vecPoints;
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        for (int i = 0;i < Count; ++i) {
            double x,y,startAngle,endAngle,rad = 0;
            int type;
            initsdk().vSDK_Shape_GetArcOrPointByIndex(ArcOrPoint,i,x,y,rad,startAngle,endAngle,type);
            DrawingData::DArcPoint arcPoint;
            arcPoint.x = x;
            arcPoint.y = y;
            arcPoint.radius = rad;
            arcPoint.angle_Rot = endAngle;
            arcPoint.angleStart = startAngle;
            vecPoints.push_back(arcPoint);
        }
        dShapePoints.vecPoints = vecPoints;
        dShapeGroup.vecShapes.push_back(dShapePoints);
        return result;
    }
    else if (strcmp(sShapeType, "ContinuousLine") == 0){ // nShapeType = 48
        void *ArcOrPoint = nullptr;
        int Count = -1;
        double LineLength = 0;
        double LineWidth = 0;
        bool IsRectangle = false;
        bool PositiveNegative = true;
        bool Filled = true;
        int result = initsdk().vSDK_Shape_GetArcOrPointsByContinuousLine(shape, ArcOrPoint, Count, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
        dShapeGroup.nShapeType = 48; dShapeGroup.positiveNegative = PositiveNegative; dShapeGroup.filled = Filled;
        DrawingData::DShapePoints dShapePoints; dShapePoints.arcOrPoint = ArcOrPoint; dShapePoints.count = Count;
        dShapePoints.length = LineLength; dShapePoints.width = LineWidth; dShapePoints.isRectangle = IsRectangle;
        dShapeGroup.vecShapes.push_back(dShapePoints);
        isPositiveNegative = PositiveNegative;
        isFull = Filled;
        return result;
    }
    else{
        return -1;
    }
}
int toolraattri::shape_addData(void* shape, void* shapeCounter, void* negShapeCounter, bool& isNegGrap, DrawingData::DShapeGroup& dShapeGroup, int iId)
{
    char* sShapeType = nullptr;
    bool isPositiveNegative = true;
    bool isFull = true;
    int result = initsdk().vSDK_Shape_GetShapeType(shape, sShapeType); // sShapeType
    result = shape_type_data(shape, sShapeType, dShapeGroup, isPositiveNegative, isFull);
    if(result != -1){
        if(isPositiveNegative){
            result = initsdk().vSDK_ShapeConter_AddShape(shapeCounter, iId, shape);
            // shapecounter_addData(shapeCounter, dShapeGroup, iId);
        }else{
            isNegGrap = isPositiveNegative;
            result = initsdk().vSDK_ShapeConter_AddShape(negShapeCounter, iId, shape);
            // shapecounter_addData(negShapeCounter, dShapeGroup, iId);
        }
    }else{
        return result;
    }
    return 1;
}
int toolraattri::shape_polygonToLine(void *shape1, void *&shape2)
{
    void* ArcOrPoint = nullptr;
    int Count = -1;
    bool PositiveNegative = false, Filled = false;
    initsdk().vSDK_Shape_GetArcOrPointsByPolygon(shape1, ArcOrPoint, Count, PositiveNegative, Filled);
    void* ArcOrPoints = nullptr;
    int arcOrPointCounts = -1;
    initsdk().vSDK_Shape_CreateArcOrPoints(ArcOrPoints);
    // // VSDK_EXPORT int vSDK_Shape_DestroyArcOrPoint(ArcOrPoints* _ArcOrPoints);
    // int vSDK_Shape_DestroyArcOrPoint(void* ArcOrPoints);
    // // VSDK_EXPORT int vSDK_Shape_AddArcOrPointByArc(ArcOrPoints* _ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int &Count);
    // int vSDK_Shape_AddArcOrPointByArc(void* ArcOrPoints, double CenterX, double CenterY, double Radius, double StartAngle, double AngleRotate, int& Count);
    for(int j = 0; j < Count/* - 1*/; ++j){
        double ArcOrPointX1 = 0, ArcOrPointY1 = 0, ArcOrPointRadius1 = 0, ArcOrPointStartAngle1 = 0, ArcOrPointAngleRotate1 = 0;
        int ArcOrPointType1 = 0;
        // double ArcOrPointX2 = 0; double ArcOrPointY2 = 0; double ArcOrPointRadius2 = 0;
        // double ArcOrPointStartAngle2 = 0; double ArcOrPointAngleRotate2 = 0; int ArcOrPointType2 = 0;
        initsdk().vSDK_Shape_GetArcOrPointByIndex(ArcOrPoint, j, ArcOrPointX1, ArcOrPointY1, ArcOrPointRadius1, ArcOrPointStartAngle1, ArcOrPointAngleRotate1, ArcOrPointType1);
        // initsdk().vSDK_Shape_GetArcOrPoint(ArcOrPoint, j + 1, ArcOrPointX2, ArcOrPointY2, ArcOrPointRadius2, ArcOrPointStartAngle2, ArcOrPointAngleRotate2, ArcOrPointType2);
        initsdk().vSDK_Shape_AddArcOrPointByArc(ArcOrPoints, ArcOrPointX1, ArcOrPointY1, ArcOrPointRadius1, ArcOrPointStartAngle1, ArcOrPointAngleRotate1, arcOrPointCounts);
    }
    initsdk().vSDK_Shape_CreateShapeByContinuousLine(ArcOrPoints, arcOrPointCounts, true, false, 0.01, shape2);
    initsdk().vSDK_Shape_DestroyArcOrPoints(ArcOrPoints);
}
int toolraattri::shape_lineToPolygon(void *shape1, void *&shape2)
{
    void *ArcOrPoints = nullptr;
    int count = -1;
    initsdk().vSDK_Shape_CreateArcOrPoints(ArcOrPoints);
    void* ArcOrPoint = nullptr;
    int Count = -1;
    double LineLength = 0, LineWidth = 0;
    bool IsRectangle = false, PositiveNegative = false, Filled = false;
    initsdk().vSDK_Shape_GetArcOrPointsByContinuousLine(shape1, ArcOrPoint, Count, LineLength, LineWidth, IsRectangle, PositiveNegative, Filled);
    for(int i = 0; i < Count; ++i){
        double ArcOrPointX = 0, ArcOrPointY = 0, ArcOrPointRadius = 0, ArcOrPointStartAngle = 0, ArcOrPointAngleRotate = 0;
        int ArcOrPointType = 0;
        initsdk().vSDK_Shape_GetArcOrPointByIndex(ArcOrPoint, i, ArcOrPointX, ArcOrPointY, ArcOrPointRadius, ArcOrPointStartAngle, ArcOrPointAngleRotate, ArcOrPointType);
        // if()
        initsdk().vSDK_Shape_AddArcOrPoint(ArcOrPoints, ArcOrPointX, ArcOrPointY, 0, 0, 0, count); // 多边形存储
    }
    initsdk().vSDK_Shape_CreateShapeByPolygon(ArcOrPoints, count, true, true, shape2);
    initsdk().vSDK_Shape_DestroyArcOrPoints(ArcOrPoints);
    // // VSDK_EXPORT int vSDK_Shape_GetArcOrPoint(ArcOrPoint _ArcOrPoint, const int PointIndex, double &ArcOrPointX, double &ArcOrPointY, double &ArcOrPointRadius, double &ArcOrPointStartAngle, double &ArcOrPointAngleRotate, int &ArcOrPointType);
    // int vSDK_Shape_GetArcOrPoint(void* ArcOrPoint, int PointIndex, double& ArcOrPointX, double& ArcOrPointY, double& ArcOrPointRadius, double& ArcOrPointStartAngle, double& ArcOrPointAngleRotate, int& ArcOrPointType);
}


int toolraattri::shapecounter_addData(void* shapeCounter, DrawingData::DShapeGroup& dShapeGroup, int iId)
{
    DrawingData::DShapePoints &vecShape = dShapeGroup.vecShapes[0];
    if(dShapeGroup.nShapeType == 1){
        initsdk().vSDK_ShapeConter_AddRound(shapeCounter, iId, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y, vecShape.vecPoints[0].radius * 2);
    }
    else if(dShapeGroup.nShapeType == 2){
        initsdk().vSDK_ShapeConter_AddRectangle(shapeCounter, iId, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y, vecShape.length, vecShape.width);
    }
    else if(dShapeGroup.nShapeType == 24){
        initsdk().vSDK_ShapeConter_AddLine(shapeCounter, iId, vecShape.vecPoints[0].x, vecShape.vecPoints[0].y, vecShape.vecPoints[1].x, vecShape.vecPoints[1].y, vecShape.width);
    }
    else if(dShapeGroup.nShapeType == 14){ // Arc
    }
    else if(dShapeGroup.nShapeType == 16){
        initsdk().vSDK_ShapeConter_AddPolygon(shapeCounter, iId, vecShape.arcOrPoint, vecShape.count);
    }
    else if(dShapeGroup.nShapeType == 48){ // ContinuousLine
    }
    else{
        return -1;
    }
    return 1;
}
int toolraattri::shapecounter_getDistance(void* shapeCounter1, void* shapeCounter2, double dMin, double dMax, void*& OBJTOOBJDISList, int& num)
{
    // 计算距离
    initsdk().vSDK_Create_CALC_OBJTOOBJ_DIS_List(OBJTOOBJDISList);
    initsdk().vSDK_ShapeConter_GetDistance(shapeCounter1, shapeCounter2, dMin, dMax, OBJTOOBJDISList, num);
}
// bIsNegGrap：有无正负片 shapeCounter:正片数据 negShapeCounter:负片数据 answerCounter:结果数据
int toolraattri::shapecounter_getSplitNegGraphicToConter(bool bIsNegGrap, void* shapeCounter, void* negShapeCounter, void* answerCounter, int IID)
{
    if(bIsNegGrap){
        initsdk().vSDK_ShapeConter_GetCUT(shapeCounter, negShapeCounter, answerCounter);
    }else{
        // answerCounter = shapeCounter;
        int shapeCount;
        initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter, shapeCount);
        for (int i = 0; i < shapeCount; ++i) {
            DrawingData::DShapeGroup dShapeGroup;
            void* shape = nullptr;
            initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
            initsdk().vSDK_ShapeConter_AddShape(answerCounter, IID + i, shape);
            initsdk().vSDK_Shape_DestroyShape(shape);
        }
    }
}
int toolraattri::shapecounter_getBox(void *shapeCounter, double& shapeCounterMinX, double &shapeCounterMinY, double &shapeCounterMaxX, double &shapeCounterMaxY)
{
    int shapeCount = -1;
    initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter, shapeCount);
    for (int i = 0; i < shapeCount; ++i) {
        DrawingData::DShapeGroup dShapeGroup;
        void* shape = nullptr; double MinX = 0.00; double MinY = 0.00; double MaxX = 0.00; double MaxY = 0.00;
        initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter, i, shape);
        initsdk().vSDK_Shape_GetShapeBox(shape, MinX, MinY, MaxX, MaxY);
        shapeCounterMinX = MinX < shapeCounterMinX ? MinX : shapeCounterMinX;
        shapeCounterMinY = MinY < shapeCounterMinY ? MinY : shapeCounterMinY;
        shapeCounterMaxX = MaxX > shapeCounterMaxX ? MaxX : shapeCounterMaxX;
        shapeCounterMaxY = MaxY > shapeCounterMaxY ? MaxY : shapeCounterMaxY;
        initsdk().vSDK_Shape_DestroyShape(shape);
    }
}
int toolraattri::shapecounter_setCurData(void *oldShapeCounter, void *newShapeCounter, int& iId)
{
    int shapeCount;
    initsdk().vSDK_ShapeConter_GetShapeCount(oldShapeCounter, shapeCount);
    for (int i = 0; i < shapeCount; ++i) {
        void* shape = nullptr; iId++;
        initsdk().vSDK_ShapeConter_GetShapeByIndex(oldShapeCounter, i, shape);
        initsdk().vSDK_ShapeConter_AddShape(newShapeCounter, iId, shape);
        initsdk().vSDK_Shape_DestroyShape(shape);
    }
    return shapeCount;
}
int toolraattri::shapecounter_copy(void *shapeCounter1, int& startIndex, void *shapeCounter2) // 带0默认从1开始
{
    int _iShapeCount = -1;
    initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter1, _iShapeCount);
    for(int i = 0; i < _iShapeCount; ++i) {
        void *shape = nullptr;
        initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter1, i, shape);
        initsdk().vSDK_ShapeConter_AddShape(shapeCounter2, startIndex += 1, shape);
        initsdk().vSDK_Shape_DestroyShape(shape);
    }
}
int toolraattri::shapecounter_isCover(void *shapeCounter1, void *shapeCounter2, void *conterresult)
{
    initsdk().vSDK_ShapeConter_GetCUT(shapeCounter1, shapeCounter2, conterresult); // 用cut判断shapeCounter1是否被shapeCounter2包裹
    int _ShapeCount = 0;
    initsdk().vSDK_ShapeConter_GetShapeCount(conterresult, _ShapeCount);
    return _ShapeCount;
}
int toolraattri::shapecounter_ploygonToPoints(void *shapeCounter1, double MIU, int& iStartIndex, void *shapeCounter2)
{
    int profileLayerCount = -1;
    initsdk().vSDK_ShapeConter_GetShapeCount(shapeCounter1, profileLayerCount);
    for(int i = 0; i < profileLayerCount; ++i){
        void* ArcOrPoints = nullptr; int ArcOrPointCount = -1;
        initsdk().vSDK_Shape_CreateArcOrPoints(ArcOrPoints);
        void *shape = nullptr; void* ArcOrPoint = nullptr; int Count = -1; bool PositiveNegative = false; bool Filled = false;
        initsdk().vSDK_ShapeConter_GetShapeByIndex(shapeCounter1, i, shape);
        initsdk().vSDK_Shape_GetArcOrPointsByPolygon(shape, ArcOrPoint, Count, PositiveNegative, Filled);
        initsdk().vSDK_Shape_DestroyShape(shape);
        for(int j = 0; j < Count; ++j){
            double ArcOrPointX = 0; double ArcOrPointY = 0; double ArcOrPointRadius = 0;
            double ArcOrPointStartAngle = 0; double ArcOrPointAngleRotate = 0; int ArcOrPointType = 0;
            initsdk().vSDK_Shape_GetArcOrPointByIndex(ArcOrPoint, j, ArcOrPointX, ArcOrPointY, ArcOrPointRadius, ArcOrPointStartAngle, ArcOrPointAngleRotate, ArcOrPointType);
            initsdk().vSDK_Shape_AddArcOrPoint(ArcOrPoints, ArcOrPointX, ArcOrPointY, ArcOrPointRadius, ArcOrPointStartAngle, ArcOrPointAngleRotate, ArcOrPointCount);
        }
        void* Points = nullptr;
        int PointsCount = -1;
        initsdk().vSDK_Shape_CreatePoints(Points);
        initsdk().vSDK_ArcOrPoints_To_Points(ArcOrPoints, ArcOrPointCount, MIU, Points, PointsCount);
        for(int i = 0; i < PointsCount - 1; ++i) {
            double DX1 = 0.00;
            double DY1 = 0.00;
            initsdk().vSDK_Shape_GetPointByIndex(Points, i, DX1, DY1);
            double DX2 = 0.00;
            double DY2 = 0.00;
            initsdk().vSDK_Shape_GetPointByIndex(Points, i + 1, DX2, DY2);
            initsdk().vSDK_ShapeConter_AddLine(shapeCounter2, iStartIndex, DX1, DY1, DX2, DY2, 0.001);
        }
        double DX1 = 0.00;
        double DY1 = 0.00;
        initsdk().vSDK_Shape_GetPointByIndex(Points, PointsCount - 1, DX1, DY1);
        double DX2 = 0.00;
        double DY2 = 0.00;
        initsdk().vSDK_Shape_GetPointByIndex(Points, 0, DX2, DY2);
        initsdk().vSDK_ShapeConter_AddLine(shapeCounter2, iStartIndex, DX1, DY1, DX2, DY2, 0.001);
        initsdk().vSDK_Shape_DestroyPoints(Points);
        initsdk().vSDK_Shape_DestroyArcOrPoints(ArcOrPoints);
    }
}

bool toolraattri::deleteObjectsFromLayer(void *Board, int iLayerID, int iObjID)
{
    void* VYPCBLayerObjs;
    std::vector<int> Tspdeleteobj = {iObjID};
    int result = initsdk().vSDK_Layer_Create_DeleteOrOffsetData(VYPCBLayerObjs);
    if (result != 1){
        return false;
    }
    result = initsdk().vSDK_Layer_SetDeleteOrOffsetData(VYPCBLayerObjs, iLayerID, &Tspdeleteobj[0], static_cast<int>(Tspdeleteobj.size()));
    if (result != 1){
        result = initsdk().vSDK_Layer_Destroy_DeleteOrOffsetData(VYPCBLayerObjs);
        return false;
    }
    int selectlayerobjnum;
    result = initsdk().vSDK_Layer_GetDeleteOrOffsetData_Count(VYPCBLayerObjs, selectlayerobjnum);
    if (result != 1){
        result = initsdk().vSDK_Layer_Destroy_DeleteOrOffsetData(VYPCBLayerObjs);
        return false;
    }
    result = initsdk().vSDK_Layer_DeleteOrOffsetSelectobjsFromLayer(Board, 1, VYPCBLayerObjs, selectlayerobjnum, 0, 0, 0, 0, 0, 0, 0);
    if (result != 1){
        result = initsdk().vSDK_Layer_Destroy_DeleteOrOffsetData(VYPCBLayerObjs);
        return false;
    }
    result = initsdk().vSDK_Layer_Destroy_DeleteOrOffsetData(VYPCBLayerObjs);
    return true;
}

double toolraattri::atan2_check(double __y, double __x)
{
    if ((fabs(__y) < eps) && (fabs(__x) < eps)){
        return 0;
    }
    return atan2(__y, __x);
}

int toolraattri::getLinePolygon_Num(DrawingData::DPOINT *pt, const double &xa1, const double &ya1, const double &x2, const double &y2, const double &width, const double _dstep, const int _iEachRadianNum_Half)
{
    double angle = atan2_check(y2 - ya1, x2 - xa1);
    angle += M_PI_2;
    double dia2 = width * 0.5;

    double angle2 = angle + M_PI;
    for (int i = 0; i <= _iEachRadianNum_Half; i++)
    {
        double r = _dstep * i;
        double dang1 = angle + r;
        pt[i].x = xa1 + dia2 * cos(dang1);
        pt[i].y = ya1 + dia2 * sin(dang1);

        double dang2 = angle2 + r;
        int ib = i + _iEachRadianNum_Half + 1;
        pt[ib].x = x2 + dia2 * cos(dang2);
        pt[ib].y = y2 + dia2 * sin(dang2);
    }
    return 0;
}
double toolraattri::Get_Arc_EachRadian_ByPerimeter(const double _dCircleSplitLen, const double _dia, int &_iEachRadianNum_Half)
{
    _iEachRadianNum_Half = 4;
    double dArcStep = ARC_TO_POL_4AGL;
    if (_dia > 5e-2) {
        //double dPerimeter = fabs(2 * M_PI * sub_ARCP.dia * fabs(sub_ARCP.angleEnd / (2.0 * M_PI)));
        //double dPerimeter =  fabs(sub_ARCP.dia * sub_ARCP.angleEnd);
        double dPerimeter = fabs(_dia * 2.0 * M_PI);
        //int iNNN = dPerimeter / 0.1;
        //int iNNN = dPerimeter / 0.0254;
        int iNNN = dPerimeter / _dCircleSplitLen;
        if (iNNN >= 360) {
            _iEachRadianNum_Half = 180;
            dArcStep = ARC_TO_POL_180AGL;
        }
        else if (iNNN >= 180) {
            _iEachRadianNum_Half = 90;
            dArcStep = ARC_TO_POL_90AGL;
        }
        else if (iNNN >= 120) {
            _iEachRadianNum_Half = 60;
            dArcStep = ARC_TO_POL_60AGL;
        }
        else if (iNNN >= 96) {
            _iEachRadianNum_Half = 48;
            dArcStep = ARC_TO_POL_48AGL;
        }
        else if (iNNN >= 72) {
            _iEachRadianNum_Half = 36;
            dArcStep = ARC_TO_POL_36AGL;
        }
        else if (iNNN >= 60) {
            _iEachRadianNum_Half = 30;
            dArcStep = ARC_TO_POL_30AGL;
        }
        else if (iNNN >= 48) {
            _iEachRadianNum_Half = 24;
            dArcStep = ARC_TO_POL_24AGL;
        }
        else if (iNNN <= 8) {
            _iEachRadianNum_Half = 4;
            dArcStep = ARC_TO_POL_4AGL;
        }
        else if (iNNN <= 16) {
            _iEachRadianNum_Half = 8;
            dArcStep = ARC_TO_POL_8AGL;
        }else {
            /*_iEachRadianNum_Half = iNNN / 2;
            if ((_iEachRadianNum_Half % 2) == 1)
            {
                _iEachRadianNum_Half--;
            }
            double dNum = _iEachRadianNum_Half;
            dArcStep = M_PI / dNum;*/
            _iEachRadianNum_Half = 18;
            dArcStep = ARC_TO_POL_18AGL;
        }
        /*else if (iNNN <= 36)
        {
            _iEachRadianNum_Half = 18;
            dArcStep = ARC_TO_POL_18AGL;
        }
        else
        {
            _iEachRadianNum_Half = 36;
            dArcStep = ARC_TO_POL_36AGL;
        }*/
    }
    return dArcStep;
}
int toolraattri::getLinePolygon(std::vector<DrawingData::DPOINT> &Polygon_ps, double StartX, double StartY, double EndX, double EndY, double LineWidth)
{
    int _iEachRadianNum_Half = 0;
    double r_half = LineWidth * 0.5;
    double dEachRadian = Get_Arc_EachRadian_ByPerimeter(0.0254, r_half, _iEachRadianNum_Half);

    int iAllNum = _iEachRadianNum_Half * 2 + 2;
    Polygon_ps.resize(iAllNum);
    getLinePolygon_Num(&(Polygon_ps[0]), StartX, StartY, EndX, EndY, LineWidth, dEachRadian, _iEachRadianNum_Half);

    // double width = LineWidth;
    // // 计算线段的方向向量
    // double sdir_X = EndX - StartX;
    // double sdir_Y = EndY - StartY;
    // double edir_X = StartX - EndX;
    // double edir_Y = StartY - EndY;
    // // 计算与线段垂直的向量（不是单位向量，但在这个应用中足够用）
    // double sperp_X = -(sdir_Y);
    // double sperp_Y = sdir_X;
    // double eperp_X = -(edir_Y);
    // double eperp_Y = edir_X;
    // // 计算线段两端点的左右两点坐标
    // double sperpLength = qSqrt(sperp_X * sperp_X + sperp_Y * sperp_Y);
    // double svertex1_X = StartX + sperp_X * width / sperpLength;
    // double svertex1_Y = StartY + sperp_Y * width / sperpLength;
    // double svertex2_X = StartX - sperp_X * width / sperpLength;
    // double svertex2_Y = StartY - sperp_Y * width / sperpLength;
    // double eperpLength = qSqrt(eperp_X * eperp_X + eperp_Y * eperp_Y);
    // double evertex1_X = EndX + eperp_X * width / eperpLength;
    // double evertex1_Y = EndY + eperp_Y * width / eperpLength;
    // double evertex2_X = EndX - eperp_X * width / eperpLength;
    // double evertex2_Y = EndY - eperp_Y * width / eperpLength;

    // double dis = qSqrt(pow(StartY - EndY, 2) + pow(EndX - StartX, 2));
    // // 计算延伸后的两端点坐标
    // double extended_StartX = StartX + (StartX - EndX) / dis * width;
    // double extended_StartY = StartY + (StartY - EndY) / dis * width;
    // double extended_EndX = EndX + (EndX - StartX) / dis * width;
    // double extended_EndY = EndY + (EndY - StartY) / dis * width;

    // double MIU = 0.0254; int startCount = -1;
    // void *startArcOrPoints = nullptr;
    // initsdk().vSDK_Shape_CreateArcOrPoint(startArcOrPoints);
    // initsdk().vSDK_Shape_AddArcOrPointByArcThreeDrop(startArcOrPoints, svertex1_X, svertex1_Y, extended_StartX, extended_StartY, svertex2_X, svertex2_Y, startCount);
    // // 线存储(弧转线接口)
    // void* startPoints = nullptr;
    // int startPointsCount = -1;
    // initsdk().vSDK_Shape_CreatePoints(startPoints);
    // initsdk().vSDK_ArcOrPoints_To_Points(startArcOrPoints, startCount, MIU, startPoints, startPointsCount);
    // for(int i = 0; i < startPointsCount; ++i) {
    //     DPOINT point;
    //     initsdk().vSDK_Shape_GetPointByIndex(startPoints, i, point.x, point.y);
    //     Polygon_ps.push_back(point);
    // }
    // initsdk().vSDK_Shape_DestroyPoints(startPoints);

    // void *endArcOrPoints = nullptr;
    // initsdk().vSDK_Shape_CreateArcOrPoint(endArcOrPoints); int endCount = -1;
    // initsdk().vSDK_Shape_AddArcOrPointByArcThreeDrop(endArcOrPoints, evertex1_X, evertex1_Y, extended_EndX, extended_EndY, evertex2_X, evertex2_Y, endCount);
    // // 线存储(弧转线接口)
    // void* endPoints = nullptr;
    // int endPointsCount = -1;
    // initsdk().vSDK_Shape_CreatePoints(endPoints);
    // initsdk().vSDK_ArcOrPoints_To_Points(endArcOrPoints, endCount, MIU, endPoints, endPointsCount);
    // for(int i = 0; i < endPointsCount; ++i) {
    //     DPOINT point;
    //     initsdk().vSDK_Shape_GetPointByIndex(endPoints, i, point.x, point.y);
    //     Polygon_ps.push_back(point);
    // }
    // initsdk().vSDK_Shape_DestroyPoints(endPoints);
    // return 1;
}
int toolraattri::dWidthLineToPloygon(void *shapeCounter, int IID, double dFromX, double dFromY, double dToX, double dToY, double dWidth)
{
    std::vector<DrawingData::DPOINT> Polygon_ps;
    toolraattri::getLinePolygon(Polygon_ps, dFromX, dFromY, dToX, dToY, dWidth);
    void *points = nullptr;
    int iCount = -1;
    initsdk().vSDK_Shape_CreatePoints(points);
    for(int k = 0; k < Polygon_ps.size(); ++k) {
        DrawingData::DPOINT &Polygon_p = Polygon_ps[k];
        initsdk().vSDK_Shape_SetPointsData(points, Polygon_p.x, Polygon_p.y);
    }
    initsdk().vSDK_Shape_GetPointsCount(points, iCount);
    initsdk().vSDK_ShapeConter_AddPolygon(shapeCounter, IID, points, iCount);
    initsdk().vSDK_Shape_DestroyPoints(points);
    return 1;
}

void toolraattri::readCheckInf(QSettings &settings, QString GroupName, std::vector<std::pair<int, QString>> &checkData, std::vector<QString> &lineEditInf, std::vector<int> &ruleCheck)
{
    settings.beginGroup(GroupName);
    for (int i = 0; i < 5; ++i) {
        QString key = QString("Group%1").arg(i + 1);
        int flag = settings.value(key + "/flag", 0).toInt();
        QString value = settings.value(key + "/value", "").toString();
        checkData.push_back({flag, value});
    }
    QString allowedPercentageKey = QString("allowedPercentage");
    lineEditInf.push_back(settings.value(allowedPercentageKey + "/value", "").toString());
    QString findPkgKeyWordKey = QString("findPkgKeyWord");
    lineEditInf.push_back(settings.value(findPkgKeyWordKey + "/value", "").toString());
    for (int i = 0; i < 8; ++i) {
        QString key = QString("Check%1").arg(i + 1);
        int flag = settings.value(key + "/isCheck", 0).toInt();
        ruleCheck.push_back(flag);
    }
    settings.endGroup();
}
void toolraattri::writeCheckInf(QSettings &settings, QString GroupName, const std::vector<std::pair<int, QString> > &checkData, std::vector<QString> &lineEditInf, const std::vector<int> &ruleCheck)
{
    settings.beginGroup(GroupName);
    for (int i = 0; i < checkData.size(); ++i) {
        const auto &pair = checkData[i];
        QString key = QString("Group%1").arg(i + 1);
        settings.setValue(key + "/flag", pair.first);
        settings.setValue(key + "/value", pair.second);
    }
    if (lineEditInf.size() == 2){
        QString allowedPercentageKey = QString("allowedPercentage");
        QString findPkgKeyWordKey = QString("findPkgKeyWord");
        settings.setValue(allowedPercentageKey + "/value", lineEditInf[0]);
        settings.setValue(findPkgKeyWordKey + "/value", lineEditInf[1]);
    }
    for (int i = 0; i < ruleCheck.size(); ++i) {
        const auto &pair = ruleCheck[i];
        QString key = QString("Check%1").arg(i + 1);
        settings.setValue(key + "/isCheck", pair);
    }
    settings.endGroup();
}
void toolraattri::readPkgKeyword(QSettings &settings, QString GroupName, QStringList &PkgKeywords)
{
    settings.beginGroup(GroupName);
    PkgKeywords.clear();  // 清空原有的列表
    QStringList keys = settings.childKeys();  // 获取所有子键
    for (const QString &key : keys) {
        PkgKeywords.append(settings.value(key).toString());  // 读取每个键的值并添加到列表中
    }
    settings.endGroup();
}
void toolraattri::writePkgKeyword(QSettings &settings, QString GroupName, const QStringList &keywords)
{
    settings.clear();
    settings.remove(GroupName);
    settings.beginGroup(GroupName);
    for (int i = 0; i < keywords.size(); ++i) {
        settings.setValue(QString("Keyword%1").arg(i + 1), keywords[i]);
    }
    settings.endGroup();
}
QString toolraattri::removeSurroundingAsterisks(const QString &str) {
    QString result = str;
    // 去除开头的*
    while (result.startsWith('*')) {
        result.remove(0, 1);
    }
    // 去除结尾的*
    while (result.endsWith('*')) {
        result.chop(1);
    }
    return result;
}

void toolraattri::ReadImage(QString path, QPixmap& pixmap)
{
    QImage image;
    image.load(path);
    if (image.isNull()) {
        qDebug() << "Failed to load image.";
        return; // 或者显示一个错误消息
    }
    pixmap = QPixmap::fromImage(image);
}
void toolraattri::SetImage(int pcbFlowDirection, QLabel *label, QPixmap &pixmap)
{
    label->clear();

    QSize labelSize = label->size();
    QPixmap scaledPixmap = pixmap.scaled(labelSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // 设置 QLabel 的属性
    label->setAlignment(Qt::AlignCenter);

    int rotationAngle = pcbFlowDirection; // 举例旋转90度

    QTransform transform; // 创建一个变换矩阵并应用旋转
    transform.rotate(rotationAngle);

    QPixmap rotatedPixmap = scaledPixmap.transformed(transform, Qt::SmoothTransformation);

    label->setPixmap(rotatedPixmap); // 显示缩放后的图片
}
void toolraattri::DeleteImage(QString path)
{
    QFile file(path);
    if (file.exists()) {
        bool success = file.remove();
        if (success) {
            qDebug() << "Image deleted successfully.";
        } else {
            qDebug() << "Failed to delete image.";
        }
    }
}

vSDK toolraattri::initsdk()
{
    static vSDK vSDK; // 静态局部变量 vSDK 只被初始化一次
    return vSDK;
}
