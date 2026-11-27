QT += core gui widgets multimedia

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
    sonidos.cpp \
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
    sonidos.h \
    vistajuego.h

RESOURCES += \
    recursos.qrc
