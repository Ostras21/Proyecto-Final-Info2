#include "pieza.h"

#include <cmath>

Pieza::Pieza(const QString &nombre, float x, float y)
    : Entidad(nombre, x, y, 22, 22)
{
    masa = 2;
    yInicial = y;
    tiempo = 0;
}

void Pieza::actualizar(float dt)
{
    // sube y baja un poquito para que se note
    tiempo += dt;
    pos.y = yInicial + 4 * std::sin(3 * tiempo);
}

float Pieza::getMasa() const
{
    return masa;
}
