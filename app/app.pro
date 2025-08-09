include(../Common.pri)
include(../3rdparty/3rdparty.pri)
message("msg :" + $$APP_OUTPUT_PATH)
QT       += core gui network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
greaterThan(QT_MAJOR_VERSION, 5): QT += core5compat
TEMPLATE = app
TARGET = QGraphicsTool
LIBS += -L$$APP_OUTPUT_PATH/../libs  -lmainwindow -lutils

LIBS += \
    -l$$replaceLibName(mainwindow) \
    -l$$replaceLibName(utils) \
    -l$$replaceLibName(openglgraphics) \
    -l$$replaceLibName(graphics) \
    -l$$replaceLibName(crashhandler) \
    -l$$replaceLibName(3rdparty) \


RC_ICONS = app.ico
#ICON     = app.icns

DEFINES += QT_DEPRECATED_WARNINGS
SOURCES += \
    main.cpp
OTHER_FILES += \
    app.ico
DESTDIR = $$APP_OUTPUT_PATH
RESOURCES += \
    resource.qrc
