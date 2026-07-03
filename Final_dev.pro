#版本信息
VERSION = .3.0.0.1001

#图标
#RC_ICONS = Resource/CAM365R.ico

#公司名称
QMAKE_TARGET_COMPANY = "Vayo (Shanghai) Technology Co., Ltd."

#产品名称
QMAKE_TARGET_PRODUCT = "Vayo Product"

#文件说明
QMAKE_TARGET_DESCRIPTION = "Vayo Product"

#版权信息
QMAKE_TARGET_COPYRIGHT = "Vayo (Shanghai) Technology Co., Ltd."

#-------------------------------------------------
#
# Project created by QtCreator 2024-06-07T15:44:54
#
#-------------------------------------------------

QT       += widgets core gui
TEMPLATE = lib

DEFINES += Final_dev_LIBRARY

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        Final_dev.cpp \
        changestylethread.cpp \
        interface.cpp \
        logic.cpp \
        toolraattri.cpp \
        vSDK.cpp

HEADERS += \
        Final_dev.h \
        Final_dev_global.h \
        changestylethread.h \
        drawDataStruct.h \
        interface.h \
        logic.h \
        toolraattri.h \
        vSDK.h

unix {
    target.path = /usr/lib
    INSTALLS += target
}

FORMS += \
    interface.ui

RESOURCES += \
    Resource.qrc

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# 修改至vSDK.dll相同目录
DESTDIR = $$quote(F:\VayoPro\DFX MetaLab)

#修改:   dll动态库名(后期只需要修改动态库名)
TARGET = Final_dev

DISTFILES += \
    .gitignore
