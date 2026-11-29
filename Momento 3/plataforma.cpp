#include "plataforma.h"

#include <cmath>

const float ANCHO_BALSA = 110;
const float ALTO_BALSA = 18;
const float AMPLITUD_MAXIMA = 70;

Plataforma::Plataforma(float x, float y, float ancho, float alto)
    : Entidad("plataforma", x, y, ancho, alto)
{
    flota = false;
    yEquilibrio = y;
    masa = 0;
    rigidez = 0;
    amortiguamiento = 0;
    amplitud = 0;
    tiempoGolpe = 0;
    hundimiento = 0;
}

Plataforma::Plataforma(float x, float yEquilibrio)
    : Entidad("balsa", x, yEquilibrio, ANCHO_BALSA, ALTO_BALSA)
{
    flota = true;
    this->yEquilibrio = yEquilibrio;
    masa = 200;
    rigidez = 4000;
    amortiguamiento = 1.5f;
    amplitud = 0;
    tiempoGolpe = 0;
    hundimiento = 0;
}

void Plataforma::actualizar(float dt)
{
    // las fijas no se mueven
    if (!flota) {
        return;
    }
    // oscilador amortiguado: y = A * e^(-b t) * sen(w t)
    tiempoGolpe += dt;
    float frecuencia = std::sqrt(rigidez / masa - amortiguamiento * amortiguamiento);
    hundimiento = amplitud * std::exp(-amortiguamiento * tiempoGolpe)
                  * std::sin(frecuencia * tiempoGolpe);
    pos.y = yEquilibrio + hundimiento;
}

void Plataforma::recibirGolpe(float masaQueCae, float velocidadCaida)
{
    if (!flota) {
        return;
    }
    // el golpe le pasa su cantidad de movimiento a la balsa
    float velocidadInicial = masaQueCae * velocidadCaida / masa;
    float frecuencia = std::sqrt(rigidez / masa - amortiguamiento * amortiguamiento);
    amplitud = velocidadInicial / frecuencia;
    if (amplitud > AMPLITUD_MAXIMA) {
        amplitud = AMPLITUD_MAXIMA;
    }
    tiempoGolpe = 0;
}

void Plataforma::setEquilibrio(float y)
{
    yEquilibrio = y;
}

float Plataforma::getHundimiento() const
{
    return hundimiento;
}
