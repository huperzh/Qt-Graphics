include(../libs.pri)

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += UTILS_LIBRARY

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    hostosinfo.cpp \
    logasync.cpp \
    utils.cpp

HEADERS += \
    hostosinfo.h \
    logasync.h \
    osspecificaspects.h \
    singleton.hpp \
    taskqueue.h \
    utils_global.h \
    utils.h
