#include "plataforma.h"

Plataforma::Plataforma(float x, float y, float ancho, float alto)
    : Entidad("plataforma", x, y, ancho, alto)
{
}

Plataforma::Plataforma(const QString &nombre, float x, float y, float ancho, float alto)
    : Entidad(nombre, x, y, ancho, alto)
{
}

void Plataforma::actualizar(float dt)
{
    // las plataformas fijas no se mueven
    (void)dt;
}
