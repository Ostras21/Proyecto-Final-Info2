#include "juego.h"
#include "nivelembalse.h"
#include "nivelciudad.h"
#include "dificultad.h"
#include "jimmy.h"

#include <stdexcept>

Juego::Juego()
{
    nivel = nullptr;
    embalse = nullptr;
    ciudad = nullptr;
    numeroNivel = 0;
    dificultad = 2;
    puntaje = 0;
    puntajeSumado = false;
}

Juego::~Juego()
{
    delete nivel;
}

void Juego::iniciarNivel(int numero)
{
    if (numero != 1 && numero != 2) {
        throw std::out_of_range("el juego solo tiene los niveles 1 y 2");
    }

    // primero se arma el nuevo, asi si falla no se pierde el que estaba
    NivelEmbalse *nuevoEmbalse = nullptr;
    NivelCiudad *nuevaCiudad = nullptr;
    if (numero == 1) {
        nuevoEmbalse = new NivelEmbalse();
        puntaje = 0;
    } else {
        nuevaCiudad = new NivelCiudad(crearPerfil(dificultad));
    }

    delete nivel;
    embalse = nuevoEmbalse;
    ciudad = nuevaCiudad;
    if (numero == 1) {
        nivel = embalse;
    } else {
        nivel = ciudad;
    }
    numeroNivel = numero;
    puntajeSumado = false;
}

void Juego::actualizar(float dt, const Controles &controles)
{
    if (nivel == nullptr) {
        return;
    }
    nivel->actualizar(dt, controles);

    // el puntaje del nivel se suma una sola vez, cuando lo gana
    if (nivel->getEstado() == GANADO && !puntajeSumado) {
        puntaje += int(nivel->tiempoRestante()) * 10;
        if (numeroNivel == 1) {
            puntaje += nivel->getJimmy()->getVidas() * 100;
        } else {
            puntaje += int(nivel->getJimmy()->getBateria()) * 5;
        }
        puntajeSumado = true;
    }
}

void Juego::setDificultad(int dificultad)
{
    // crearPerfil lanza la excepcion si el numero no sirve
    crearPerfil(dificultad);
    this->dificultad = dificultad;
}

int Juego::getDificultad() const
{
    return dificultad;
}

int Juego::getNumeroNivel() const
{
    return numeroNivel;
}

int Juego::getPuntaje() const
{
    return puntaje;
}

Nivel *Juego::getNivel() const
{
    return nivel;
}

NivelEmbalse *Juego::getEmbalse() const
{
    return embalse;
}

NivelCiudad *Juego::getCiudad() const
{
    return ciudad;
}
