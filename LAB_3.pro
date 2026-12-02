TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        ExchangeSort.cpp \
        GnomeSort.cpp \
        InsertionSort.cpp \
        SelectionSort.cpp \
        main.cpp

HEADERS += \
    ExchangeSort.h \
    GnomeSort.h \
    InsertionSort.h \
    SelectionSort.h
