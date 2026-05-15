#ifndef LOGIC_H
#define LOGIC_H

#include "vSDK.h"
#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <vector>

struct GraphicInfo {
    int objIndex = -1;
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

class logic : public QDialog
{
public:
    explicit logic(QWidget* parent = nullptr);
    ~logic();
    void Init();
    int run();

private:
    void onRunClicked();
    void setupUI();
    bool initSDK();
    int findGerberLayer(QString& outLayerName);
    bool extractGraphics(int layerId, std::vector<GraphicInfo>& graphics);
    bool detectCollisions(const std::vector<GraphicInfo>& graphics, std::vector<CollisionResult>& results);
    double calcShapeCounterArea(void* shapeCounter);
    bool addOverlapShapesToLayer(const std::vector<CollisionResult>& results, int layerId);
    void updateUI(const std::vector<CollisionResult>& results);
    bool checkLayerExists(const QString& layerName);
    void clearGraphics(std::vector<GraphicInfo>& graphics);
    void clearResults(std::vector<CollisionResult>& results);
    void clearShapeCounterShapes(void* shapeCounter);

    vSDK m_vSDK;
    void* JOB_PTR = nullptr;
    void* PCB_PTR = nullptr;
    void* BOARD_PTR = nullptr;
    int m_gerberLayerId = -1;
    QString m_layerName;

    QLabel* m_countLabel = nullptr;
    QTableWidget* m_table = nullptr;
    QPushButton* m_runBtn = nullptr;
};

#endif // LOGIC_H
