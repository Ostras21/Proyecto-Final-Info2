#include "balsa.h"

#include <cmath>

const float AMPLITUD_MAXIMA = 70;

Balsa::Balsa(float x, float yEquilibrio)
    : Plataforma("balsa", x, yEquilibrio, 110, 18)
{
    this->yEquilibrio = yEquilibrio;
    masa = 200;
    rigidez = 4000;
    amortiguamiento = 1.5f;
    amplitud = 0;
    tiempoGolpe = 0;
    hundimiento = 0;
}

void Balsa::actualizar(float dt)
{
    // oscilador amortiguado: y = A * e^(-b t) * sen(w t)
    tiempoGolpe += dt;
    float frecuencia = std::sqrt(rigidez / masa - amortiguamiento * amortiguamiento);
    hundimiento = amplitud * std::exp(-amortiguamiento * tiempoGolpe)
                  * std::sin(frecuencia * tiempoGolpe);
    pos.y = yEquilibrio + hundimiento;
}

void Balsa::recibirGolpe(float masaQueCae, float velocidadCaida)
{
    // el golpe le pasa su cantidad de movimiento a la balsa
    float velocidadInicial = masaQueCae * velocidadCaida / masa;
    float frecuencia = std::sqrt(rigidez / masa - amortiguamiento * amortiguamiento);
    amplitud = velocidadInicial / frecuencia;
    if (amplitud > AMPLITUD_MAXIMA) {
        amplitud = AMPLITUD_MAXIMA;
    }
    tiempoGolpe = 0;
}

void Balsa::setEquilibrio(float y)
{
    yEquilibrio = y;
}

float Balsa::getHundimiento() const
{
    return hundimiento;
}
