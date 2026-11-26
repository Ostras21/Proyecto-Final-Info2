QT += core gui widgets

CONFIG += c++17

TARGET = JimmyNeutron
TEMPLATE = app

SOURCES += \
    main.cpp \
    entidad.cpp \
    jimmy.cpp \
    plataforma.cpp \
    balsa.cpp \
    gancho.cpp \
    pieza.cpp \
    gallinazo.cpp \
    nivel.cpp \
    nivelembalse.cpp \
    vistajuego.cpp

HEADERS += \
    vector2d.h \
    entidad.h \
    jimmy.h \
    plataforma.h \
    balsa.h \
    gancho.h \
    pieza.h \
    gallinazo.h \
    nivel.h \
    nivelembalse.h \
    vistajuego.h
