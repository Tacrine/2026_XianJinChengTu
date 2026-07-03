QT += widgets

TEMPLATE = lib

DEFINES += EMPTYEXAMPLEWITHUI_LIBRARY

TRANSLATIONS = \

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        changestylethread.cpp \
        emptyExampleWithUI.cpp \
        interface.cpp \
        logic.cpp \
        toolraattri.cpp \
        vSDK.cpp

HEADERS += \
        changestylethread.h \
        drawDataStruct.h \
        emptyExampleWithUI.h \
        emptyExampleWithUI_global.h \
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

# 修改至vSDK.dll相同目录
DESTDIR = $$quote(F:\VayoPro\DFX MetaLab)
# 修改dll动态库名
TARGET = Final_dev
