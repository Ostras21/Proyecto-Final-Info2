#include "ladron.h"
#include "jimmy.h"

#include <cmath>
#include <stdexcept>

const float TIEMPO_DESVIO = 0.35f;
const float DESCANSO_LADRON = 6;

Ladron::Ladron(const QVector<Vector2D> &ruta, float vision)
    : Entidad("ladron", 0, 0, 30, 30)
{
    if (ruta.isEmpty()) {
        throw std::invalid_argument("la ruta del ladron no puede estar vacia");
    }
    this->ruta = ruta;
    this->vision = vision;
    siguiente = 0;
    rapidez = 105;
    aturdido = 0;
    descanso = 0;
    descubierto = 0;
    persiguiendo = false;
    saboteando = false;
    tiempoDesvio = 0;
    pos.x = ruta[0].x - ancho / 2;
    pos.y = ruta[0].y - alto / 2;
    destino = ruta[0];
}

void Ladron::actualizar(float dt)
{
    if (descubierto > 0) {
        descubierto -= dt;
    }
    if (aturdido > 0) {
        aturdido -= dt;
        return;
    }
    if (descanso > 0) {
        descanso -= dt;
    }

    // primero jimmy si lo esta viendo, despues el sabotaje y si no la ronda
    float paso = rapidez * dt;
    destino = ruta[siguiente];
    if (saboteando) {
        destino = puntoSabotaje;
    }
    if (persiguiendo) {
        destino = puntoJimmy;
        paso *= 1.25f;
    }
    saboteando = false;

    if (tiempoDesvio > 0) {
        tiempoDesvio -= dt;
        pos.x += desvio.x * paso;
        pos.y += desvio.y * paso;
        return;
    }

    float dx = destino.x - (pos.x + ancho / 2);
    float dy = destino.y - (pos.y + alto / 2);
    float distancia = std::sqrt(dx * dx + dy * dy);

    if (distancia < 6) {
        // llego a la esquina, sigue con la otra
        if (!persiguiendo) {
            siguiente = (siguiente + 1) % ruta.size();
        }
        return;
    }
    pos.x += dx / distancia * paso;
    pos.y += dy / distancia * paso;
}

void Ladron::mirar(const Jimmy &jimmy)
{
    float dx = (jimmy.getX() + jimmy.getAncho() / 2) - (pos.x + ancho / 2);
    float dy = (jimmy.getY() + jimmy.getAlto() / 2) - (pos.y + alto / 2);
    persiguiendo = descanso <= 0 && std::sqrt(dx * dx + dy * dy) < vision;
    if (persiguiendo) {
        puntoJimmy = Vector2D(jimmy.getX() + jimmy.getAncho() / 2,
                              jimmy.getY() + jimmy.getAlto() / 2);
    }
}

void Ladron::irA(Vector2D punto)
{
    if (descanso > 0) {
        return;
    }
    puntoSabotaje = punto;
    saboteando = true;
}

void Ladron::aturdir(float segundos)
{
    aturdido = segundos;
    descanso = DESCANSO_LADRON;
    persiguiendo = false;
}

void Ladron::retirarse()
{
    // ya robo, se devuelve a su ronda
    descanso = DESCANSO_LADRON;
    persiguiendo = false;
}

void Ladron::descubrir(float segundos)
{
    descubierto = segundos;
}

void Ladron::chocoConPared(bool enX, bool enY)
{
    if (!enX && !enY) {
        return;
    }
    // si la pared lo frena en un eje, camina por el otro hacia donde iba
    float dx = destino.x - (pos.x + ancho / 2);
    float dy = destino.y - (pos.y + alto / 2);
    if (enX) {
        desvio = Vector2D(0, dy >= 0 ? 1 : -1);
    } else {
        desvio = Vector2D(dx >= 0 ? 1 : -1, 0);
    }
    tiempoDesvio = TIEMPO_DESVIO;
}

bool Ladron::estaAturdido() const
{
    return aturdido > 0;
}

bool Ladron::puedeMolestar() const
{
    return aturdido <= 0 && descanso <= 0;
}

bool Ladron::estaDescubierto() const
{
    return descubierto > 0;
}

bool Ladron::estaPersiguiendo() const
{
    return persiguiendo && aturdido <= 0;
}
