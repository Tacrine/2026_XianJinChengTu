#include "logic.h"

logic::logic(QWidget* parent) {
    mainWidget = parent;
}

int logic::run()
{
    // 打开选择文件保存路径窗口
    QString filePath = QFileDialog::getSaveFileName(mainWidget, "Save File", "", "All Files (*);;Text Files (*.txt)");
    if (filePath.isEmpty())
    {
        qDebug() << "用户取消选择文件路径";
        return -1;
    }
/*
    // 初始化vSDK
    QString exepath = QApplication::applicationDirPath();
    // 将字符串转换为const char*类型传递给vSDK初始化接口
    if (vSDK.vSDK_Init(exepath.toStdString().c_str()) != 1)
    {
        qDebug() << "vSDK初始化失败";
        return -1;  
    }
*/
    int layerCount = -1;    // 记录层的个数
    if(tools::tools_GetBoardLayerCount(BOARD_PTR, JOB_PTR, PCB_PTR, layerCount) != 1) // 初始化vSDK并获取当前Board指针,Job指针,Pcb指针和层的个数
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

    return 0;
}