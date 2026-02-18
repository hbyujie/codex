QT       += core gui widgets

CONFIG   += c++11

TARGET = AdaptiveUi
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/MainWindow.cpp \
    src/DpiScaler.cpp

HEADERS += \
    src/MainWindow.h \
    src/DpiScaler.h
