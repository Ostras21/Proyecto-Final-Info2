#include "jimmy.h"

// cada pieza del generador pesa esto
const float MASA_PIEZA = 3;

Jimmy::Jimmy(float x, float y)
    : Entidad(x, y, 32, 48)
{
    masa = 40;
    gravedad = 1400;
    impulso = 26000;
    rapidez = 220;
    piezas = 0;
    enSuelo = false;
}

void Jimmy::actualizar(float dt)
{
    // movimiento parabolico: en x va parejo y en y lo jala la gravedad
    if (!enSuelo) {
        vel.y += gravedad * dt;
    }
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}

void Jimmy::caminar(int direccion)
{
    vel.x = direccion * rapidez;
}

void Jimmy::saltar()
{
    if (!enSuelo) {
        return;
    }
    // entre mas piezas cargue, menos alto salta
    vel.y = -impulso / masaTotal();
    enSuelo = false;
}

void Jimmy::aterrizar(float ySuelo)
{
    pos.y = ySuelo - alto;
    vel.y = 0;
    enSuelo = true;
}

void Jimmy::recogerPieza()
{
    piezas++;
}

int Jimmy::getPiezas() const
{
    return piezas;
}

float Jimmy::masaTotal() const
{
    return masa + piezas * MASA_PIEZA;
}

bool Jimmy::estaEnSuelo() const
{
    return enSuelo;
}
