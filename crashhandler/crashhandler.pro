include(../libs.pri)
include(../3rdparty/3rdparty.pri)
include(google_breakpad.pri)

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

DEFINES += CRASHHANDLER_LIBRARY
#LIBS += -LF:/Work/Qt-Graphics-main/bin-64/libs/ -lutils
LIBS += -L$$APP_OUTPUT_PATH/../libs -lutils
LIBS += -L$$PWD/breakpad/libs -lexception_handler

message($$PWD/breakpad)
SOURCES += \
    breakpad.cpp

HEADERS += \
    breakpad.hpp \
    crashHandler_global.h

INCLUDEPATH += $$PWD/breakpad/src
DEPENDPATH += $$PWD/breakpad/src
