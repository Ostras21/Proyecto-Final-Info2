#include "gallinazo.h"
#include "jimmy.h"

#include <cmath>

const float ALCANCE_VISTA = 200;
const float RAPIDEZ_SUBIDA = 170;
const float DESCANSO_ENTRE_PICADAS = 3;

Gallinazo::Gallinazo(float xIzquierda, float xDerecha, float altura)
    : Entidad("gallinazo", xIzquierda, altura, 36, 22)
{
    this->xIzquierda = xIzquierda;
    this->xDerecha = xDerecha;
    this->altura = altura;
    estado = PATRULLA;
    gravedad = 600;
    rapidez = 90;
    descanso = 2;
    yObjetivo = 0;
    sentido = 1;
}

void Gallinazo::actualizar(float dt)
{
    if (estado == PATRULLA) {
        // va y viene por su zona
        pos.x += sentido * rapidez * dt;
        if (pos.x < xIzquierda) {
            sentido = 1;
        }
        if (pos.x > xDerecha) {
            sentido = -1;
        }
        if (descanso > 0) {
            descanso -= dt;
        }
    } else if (estado == PICADA) {
        // la picada es un tiro parabolico: en x parejo y en y cae con gravedad
        vel.y += gravedad * dt;
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;
        if (pos.y >= yObjetivo) {
            estado = SUBIDA;
        }
    } else {
        pos.y -= RAPIDEZ_SUBIDA * dt;
        if (pos.y <= altura) {
            pos.y = altura;
            estado = PATRULLA;
            descanso = DESCANSO_ENTRE_PICADAS;
        }
    }
}

void Gallinazo::buscar(const Jimmy &jimmy)
{
    if (estado != PATRULLA || descanso > 0) {
        return;
    }
    float distancia = (jimmy.getX() + jimmy.getAncho() / 2) - (pos.x + ancho / 2);
    float caida = jimmy.getY() - pos.y;
    if (std::fabs(distancia) > ALCANCE_VISTA || caida < 40) {
        return;
    }
    // tiempo que tarda en caer hasta jimmy, y con eso la velocidad en x para llegarle
    float tiempoCaida = std::sqrt(2 * caida / gravedad);
    vel.x = distancia / tiempoCaida;
    vel.y = 0;
    yObjetivo = jimmy.getY() + 10;
    estado = PICADA;
}

bool Gallinazo::estaEnPicada() const
{
    return estado == PICADA;
}
