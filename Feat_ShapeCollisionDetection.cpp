#include <QCoreApplication>
#include <QDir>
#include <QApplication>
#include <QWidget>

#include "Feat_ShapeCollisionDetection.h"
#include "logic.h"

#if defined Q_OS_WIN32   //for win
#include <windows.h>
bool checkOnly()
{
    //  创建互斥量
    HANDLE m_hMutex = CreateMutex(NULL, FALSE, L"Mark");
    //  检查错误代码
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        //  如果已有互斥量存在则释放句柄并复位互斥量
        CloseHandle(m_hMutex);
        m_hMutex = NULL;
        //  程序退出
        return false;
    }
    else
    {
        return true;
    }
}
#endif

#if defined Q_OS_LINUX   //for linux
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
bool checkOnly()
{
    const char filename[]  = "/tmp/lockfile";
    int fd = open(filename, O_WRONLY | O_CREAT, 0644);
    int flock = lockf(fd, F_TLOCK, 0);
    if(fd == -1)
    {
        perror("open lockfile/n");
        return false;
    }
    //给文件加锁
    if(flock == -1)
    {
        perror("lock file error/n");
        return false;
    }
    //程序退出后，文件自动解锁
    return true;
}
#endif

void vSDK_Developer(QString dllpath, QWidget* parent, void* pointer)
{
    QFileInfo fileInfo(dllpath);
    QString WindowsoOjectName = fileInfo.fileName();//不同应用需要修改此名字，与dll一致
    QList<QWidget*> listwidgets = QApplication::topLevelWidgets();//遍历窗体,禁止非模态窗体重复打开
    for(int i = 0; i < listwidgets.size(); i++)
    {
        QWidget* oneWidget = listwidgets.at(i);
        if(i != listwidgets.size() - 1)
        {
            if(oneWidget->objectName() == WindowsoOjectName)
            {
                break;
            }
        }
        else
        {
            if(oneWidget->objectName() == WindowsoOjectName)
            {
                break;
            }
            else
            {
                logic* lgc = new logic(parent);
                lgc->run();
            }
        }
    }
}