#include "transformador.h"

#include <stdexcept>

Transformador::Transformador(float x, float y, float tiempoDescarga)
    : Entidad("transformador", x, y, 36, 36)
{
    if (tiempoDescarga <= 0) {
        throw std::invalid_argument("el tiempo de descarga debe ser mayor que cero");
    }
    this->tiempoDescarga = tiempoDescarga;
    voltaje = 0;
    voltajeFinal = 100;
    resistencia = 2;
    capacitancia = 1.2f;
    bloqueo = 0;
    conectado = false;
    listo = false;
}

void Transformador::actualizar(float dt)
{
    if (listo) {
        return;
    }
    if (bloqueo > 0) {
        bloqueo -= dt;
    }

    if (estaCargando()) {
        // carga de un circuito RC: V(t) = Vf * (1 - e^(-t / RC))
        // paso a paso eso es dV = (Vf - V) / (R * C) * dt
        voltaje += (voltajeFinal - voltaje) / (resistencia * capacitancia) * dt;
    } else {
        // descarga: V(t) = V0 * e^(-t / tau)
        voltaje -= voltaje / tiempoDescarga * dt;
    }

    // la curva nunca llega del todo al final, con el 95 % ya prende
    if (voltaje >= 0.95f * voltajeFinal) {
        voltaje = voltajeFinal;
        listo = true;
    }
}

void Transformador::conectar(bool jimmyCerca)
{
    conectado = jimmyCerca;
}

void Transformador::interrumpir(float segundos)
{
    bloqueo = segundos;
}

float Transformador::porcentaje() const
{
    return voltaje / voltajeFinal;
}

bool Transformador::estaCargando() const
{
    return conectado && bloqueo <= 0 && !listo;
}

bool Transformador::estaListo() const
{
    return listo;
}
