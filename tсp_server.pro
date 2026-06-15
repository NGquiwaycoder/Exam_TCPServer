QT += core network
QT -= gui
CONFIG += c++11 console
CONFIG -= app_bundle
TARGET = tcp_server

SOURCES += \
    main.cpp \
    server.cpp

HEADERS += \
    server.h