#ifndef DRAWDATASTRUCT_H
#define DRAWDATASTRUCT_H
#include <vector>

namespace DrawingData {

typedef struct tagDPOINT
{
    double x;
    double y;
    tagDPOINT() {x=0.0;y=0.0;}
    tagDPOINT(double _dx, double _dy)
    {
        x = _dx;
        y = _dy;
    }
} DPOINT;

struct DArcPoint     //此处定义多边形点
{
    double x;          //中心点x值
    double y;          //中心点y值
    double angleStart; //起始弧度
    double angle_Rot;  //旋转弧度；angle_Rot=0.0，就不是ARC而是一个点
    double radius;     //半径（半径为0时，代表一个点坐标；大于0时，代表圆弧）
    DArcPoint()
    {
        x = 0.0;
        y = 0.0;
        angleStart = 0.0;
        angle_Rot = 0.0;
        radius = 0.0;
    }
};

// typedef DArcPoint DPOINT; // 使用typedef定义别名
struct DShapePoints     //此处定义多边形点
{
    void* arcOrPoint;
    int count;
    double length;
    double width;
    bool isRectangle;
    std::vector<DArcPoint> vecPoints;
    DShapePoints()
    {
        arcOrPoint = nullptr;
        count = 0;
        length = 0.0;
        width = 0.0;
        isRectangle = false;
        vecPoints.clear();
    }
};

struct DShapeGroup     //图形组
{
    int nShapeType; // 1圆 2矩形 14
    bool positiveNegative;
    bool filled;
    std::vector<DShapePoints> vecShapes;
    DShapeGroup()
    {
        nShapeType = 0;
        positiveNegative = true;
        filled = true;
        vecShapes.clear();
    }
};

class TChangeStencilShape
{
public:
    int objid;
    std::vector<void *> Shape_List;
};

}

#endif // DRAWDATASTRUCT_H
