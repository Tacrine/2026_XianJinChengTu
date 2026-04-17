#ifndef LOGIC_H
#define LOGIC_H

#include <QDebug>
#include <QApplication>
#include <QFileDialog>

#include "vSDK.h"
#include "tools.h"

// 将字符串写入文件的类
class TxtFileWriter {
public:
    TxtFileWriter(const QString &filePath) : filePath(filePath) {}

    bool writeLines(const QStringList &lines) {
        // 打开文件
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "无法打开文件用于写入:" << filePath;
            return false;
        }

        // 将字符串写入文件
        QTextStream out(&file);
        for (const QString &line : lines) {
            out << line << "\n";
        }

        // 关闭文件
        file.close();
        return true;
    }
private:
    // 文件路径
    QString filePath;
};

class logic
{
public:
    // logic类构造函数
    logic(QWidget* parent);
    // 执行功能
    int run();

    // 绘制圆
    int Add_Circle(double circleX, double circleY, double circleDiameter, bool circleFilled,
                   bool circlePositiveNegative, int layerId, int DcodeCount, void *DcodeTable);

    // 绘制矩形
    int Add_Rectangle(double CenterX, double CenterY, double Length, double Width, bool PositiveNegative, bool Filled,
                      int layerId, int DcodeCount, void *DcodeTable);

private:
    // vSDK工具类
    vSDK vSDK;

    // Job工程指针
    void *JOB_PTR = nullptr;
    // PCB指针
    void* PCB_PTR = nullptr;
    // Board指针
    void* BOARD_PTR = nullptr;
    // Layer指针
    // void* LAYER_PTR = nullptr;

    // 选择Job路径窗口指针
    QWidget* mainWidget = nullptr;
};

#endif // LOGIC_H