#ifndef LOGIC_H
#define LOGIC_H

#include "vSDK.h"
#include <QObject>
#include <QString>
#include <vector>

struct GraphicInfo {
    int objectId = -1;
    int shapeType = 0; // 1=Circle, 2=Rectangle
    double centerX = 0.0, centerY = 0.0;
    double diameter = 0.0;
    double length = 0.0, width = 0.0;
    double minX = 0.0, minY = 0.0, maxX = 0.0, maxY = 0.0;
    double area = 0.0;
};

struct CollisionResult {
    int index = 0;
    QString layerName;
    int objectId1 = -1;
    QString position1;
    int objectId2 = -1;
    QString position2;
    double coverage = 0.0;
    void* intersectShapeCounter = nullptr;
};

class logic : public QObject
{
    Q_OBJECT

public:
    explicit logic(QWidget* parent = nullptr);
    ~logic();

    bool execute();
    int run();
    const std::vector<CollisionResult>& results() const { return m_results; }
    QString lastError() const { return m_lastError; }
    void setDllPath(const QString& path) { m_dllPath = path; }

private:
    bool initSDK();
    int findGerberLayer(QString& outLayerName);
    bool extractGraphics(int layerId, std::vector<GraphicInfo>& graphics);
    bool detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results);
    double calcShapeCounterArea(void* shapeCounter);
    bool checkLayerExists(const QString& layerName);
    void clearResults(std::vector<CollisionResult>& results);
    void clearShapeCounterShapes(void* shapeCounter);

    vSDK m_vSDK;
    void* JOB_PTR = nullptr;
    void* PCB_PTR = nullptr;
    void* BOARD_PTR = nullptr;
    int m_gerberLayerId = -1;
    QString m_layerName;

    std::vector<CollisionResult> m_results;
    QString m_lastError;
    QString m_dllPath;
};

#endif // LOGIC_H
