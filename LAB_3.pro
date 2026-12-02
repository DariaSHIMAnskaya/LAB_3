TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        ExchangeSort.cpp \
        GnomeSort.cpp \
        InsertionSort.cpp \
        main.cpp

HEADERS += \
    ExchangeSort.h \
    GnomeSort.h \
    InsertionSort.h
