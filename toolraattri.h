#ifndef TOOLRAATTRI_H
#define TOOLRAATTRI_H
#include <QString>
#include <drawDataStruct.h>
#include <vSDK.h>
#include <QDateTime>
#include <QSettings>
#include <QLabel>

class toolraattri
{
public:

    toolraattri();

    static void Log_Info(std::string info); // 打印当前时间
    static bool checkDouble(double a, double b, double epsilon = 0.01);
    static double preciseRound(double value, int precision); // 保留precision位小数
    static bool CheckStrIncludeKeyword(const std::string& str, const std::vector<std::string>& keywords); // 检查关键字时使用

    static int init_getBoardLayercount(void*& Board, int &layercount); // 通过初始化获取LayerCount;
    static int init_getBoardLayercount(void*& Board, void *&Job, void *&Pcb, int &layercount);

    static int type_getLayeridName(void*& Board, int layercount, int& ilayerid, char* name, int layerType); // 通过layerType获取层ilayerid和name

    static int layer_getLayerid(void* Board, void* layer, int& layerid);
    static int layerid_getObjCount(void* Board, int layerid, int& iObjCount); // 通过layerid获取obj数量
    static int layerid_getLayerGraphicObj(void* Board, int &LayerID, int StartCount, void *ShapeConter); // 获取整层数据
    static int layerid_getAnyLayerGraphicObj(void* Board, int &LayerID, int StartCount, void *ShapeConter);
    static int layerid_addShape(void* Board, int layerid, void* shape, int shapeIndex, DrawingData::DShapeGroup& dShapeGroup,int& layerObjectId, bool bringDcode, double X, double Y); // 层中添加数据(带Dcode或者不带)
    static int layerid_addShapeCounter(void* Board, int ilayerid, void* shapeCounter); // 层中添加数据(带Dcode或者不带)
    static int layerid_addDCode(void* Board, int ilayerid, void* shapeCounter); //
    static int layerid_changeObjectShape(void* Board, int ilayerid, std::vector<DrawingData::TChangeStencilShape> &redoTopChangeStencilShape_Lists);

    static int board_createLayer(void* Board, int& ilayerid, QString layername); // 创建层(存在及进行删除)

    static int shape_type_data(void* shape, char* sShapeType, DrawingData::DShapeGroup& dShapeGroup, bool& isPositiveNegative, bool& isFull); // 通过shape和shapetype获取数据结构
    static int shape_addData(void* shape, void* shapeCounter, void* negShapeCounter, bool& isNegGrap, DrawingData::DShapeGroup& dShapeGroup, int iId); // 添加shapeCounter数据(分正负片)
    static int shape_polygonToLine(void *shape1, void *&shape2); // shape类型结构多边形数据转连续的线数据
    static int shape_lineToPolygon(void *shape1, void *&shape2); // shape类型结构连续的线数据转多边形数据

    static int shapecounter_addData(void* shapeCounter, DrawingData::DShapeGroup& dShapeGroup, int iId); // 将数据结构添加进shapeCounter计算的接口中
    static int shapecounter_getDistance(void* shapeCounter1, void* shapeCounter2, double dMin, double dMax, void*& OBJTOOBJDISList, int& num); // 获取shapeCounter间距离
    static int shapecounter_getSplitNegGraphicToConter(bool bIsNegGrap, void* shapeCounter, void* negShapeCounter, void* answerCounter, int IID); // 负片数据裁剪正片数据
    static int shapecounter_getBox(void* shapeCountervoid, double& shapeCounterMinX, double &shapeCounterMinY, double &shapeCounterMaxX, double &shapeCounterMaxY); // 获取shapecounter数据包围盒(数据坐标为值相加除二)
    static int shapecounter_setCurData(void *oldShapeCounter, void *newShapeCounter, int& iId); // 设置shapeCounter中IID值
    static int shapecounter_copy(void* shapeCounter1, int& startIndex, void* shapeCounter2); // shapeconter拷贝,用于修改序号
    static int shapecounter_isCover(void *shapeCounter1, void *shapeCounter2, void *conterresult);
    static int shapecounter_ploygonToPoints(void* shapeCounter1, double MIU, int& iStartIndex, void* shapeCounter2);

    static bool deleteObjectsFromLayer(void* Board,int iLayerID, int iObjID);

    static double atan2_check(double __y, double __x); // 带宽度的线转多边形数据
    static int getLinePolygon_Num(DrawingData::DPOINT *pt, const double &xa1, const double &ya1, const double &x2, const double &y2, const double &width,
                                  const double _dstep, const int _iEachRadianNum_Half);
    static double Get_Arc_EachRadian_ByPerimeter(const double _dCircleSplitLen, const double _dia, int &_iEachRadianNum_Half);
    static int getLinePolygon(std::vector<DrawingData::DPOINT> &Polygon_ps, double StartX, double StartY, double EndX, double EndY, double LineWidth); // 带宽度的线转换为多边形数据(孔层数据做touch时可用)
    static int dWidthLineToPloygon(void *shapeCounter, int IID, double dFromX, double dFromY, double dToX, double dToY, double dWidth);

    static void readCheckInf(QSettings &settings, QString GroupName, std::vector<std::pair<int, QString>>& checkData, std::vector<QString>& lineEditInf, std::vector<int>& ruleCheck); // 设置勾选状态以及检查值
    static void writeCheckInf(QSettings &settings, QString GroupName, const std::vector<std::pair<int, QString>>& checkData, std::vector<QString>& lineEditInf, const std::vector<int>& ruleCheck);
    static void readPkgKeyword(QSettings &settings, QString GroupName, QStringList& PkgKeywords); // 设置关键字专用("*xxx*"格式)
    static void writePkgKeyword(QSettings &settings, QString GroupName, const QStringList &keywords);
    static QString removeSurroundingAsterisks(const QString &str);

    static void ReadImage(QString path, QPixmap& pixmap); // 读取图片
    static void SetImage(int pcbFlowDirection, QLabel *label, QPixmap &pixmap); // 展示图片
    static void DeleteImage(QString path); // 删除图片

    static vSDK initsdk();
};

#endif // TOOLRAATTRI_H
