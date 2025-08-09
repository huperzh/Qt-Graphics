include(../libs.pri)

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += OPENGLGRAPHICS_LIBRARY
#TARGET = $$replaceLibName(openglgraphics)

HEADERS += \
    openglgraphics_global.hpp \
    openglview.hpp

SOURCES += \
    openglview.cc

RESOURCES += \
    shader.qrc

