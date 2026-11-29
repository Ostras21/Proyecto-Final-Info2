QT += core gui widgets multimedia

CONFIG += c++17

TARGET = JimmyNeutron
TEMPLATE = app

SOURCES += \
    main.cpp \
    entidad.cpp \
    jimmy.cpp \
    plataforma.cpp \
    gancho.cpp \
    gallinazo.cpp \
    transformador.cpp \
    ladron.cpp \
    goddard.cpp \
    dificultad.cpp \
    nivel.cpp \
    nivelembalse.cpp \
    nivelciudad.cpp \
    juego.cpp \
    marcador.cpp \
    sprite.cpp \
    vistajuego.cpp

HEADERS += \
    vector2d.h \
    entidad.h \
    jimmy.h \
    plataforma.h \
    gancho.h \
    gallinazo.h \
    transformador.h \
    ladron.h \
    goddard.h \
    dificultad.h \
    nivel.h \
    nivelembalse.h \
    nivelciudad.h \
    juego.h \
    marcador.h \
    sprite.h \
    vistajuego.h

RESOURCES += \
    recursos.qrc
