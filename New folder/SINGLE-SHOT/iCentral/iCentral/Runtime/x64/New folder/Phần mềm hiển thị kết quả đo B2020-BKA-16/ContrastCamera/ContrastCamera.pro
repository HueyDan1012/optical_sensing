#-------------------------------------------------
#
# Project created by QtCreator 2018-04-13T12:28:10
#
#-------------------------------------------------

QT       += core gui testlib
QT += charts
QT += printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ContrastCamera
TEMPLATE = app

DEFINES += _AFXDLL


SOURCES += main.cpp\
        mainwindow.cpp \
    qdoublehorizontalslide.cpp \
    NTUVideoZoomWidget.cpp \
    Camera.cpp \
    CCDCtrl.cpp \
    scatterchart.cpp \
    Util.cpp \
    invertslider.cpp \
    qcustomplot.cpp

HEADERS  += mainwindow.h \
    qdoublehorizontalslide.h \
    NTUVideoZoomWidget.h \
    Camera.h \
    CCDCtrl.h \
    scatterchart.h \
    mainwindow.h \
    Util.h \
    invertslider.h \
    qcustomplot.h

FORMS    += mainwindow.ui

INCLUDEPATH += "C:\Program Files\iCentral\iCentral\Development\Include"
LIBS += "C:\Program Files\iCentral\iCentral\Development\Lib\x64\MVSDKmd.lib"
LIBS += "C:\Program Files\iCentral\iCentral\Development\Lib\x64\ImageConvert.lib"

INCLUDEPATH +="C:\Program Files (x86)\Windows Kits\10\Include\10.0.16299.0\ucrt"
LIBS += -L"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.16299.0\ucrt\x64"

include("3rdparty\QtXlsxWrite\src\xlsx\qtxlsx.pri")

RESOURCES += \
    resource.qrc
