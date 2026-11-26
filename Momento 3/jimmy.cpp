#include "jimmy.h"

// que tanto puede corregir el rumbo en el aire despues de soltarse
const float CONTROL_AIRE = 350;

Jimmy::Jimmy(float x, float y)
    : Entidad("jimmy", x, y, 32, 48)
{
    masa = 40;
    carga = 0;
    gravedad = 1400;
    impulso = 26000;
    rapidez = 220;
    piezas = 0;
    enSuelo = false;
    colgado = false;
    lanzado = false;
    direccion = 0;
}

void Jimmy::actualizar(float dt)
{
    // colgado lo mueve el gancho
    if (colgado) {
        return;
    }
    // movimiento parabolico: en x va parejo y en y lo jala la gravedad
    if (!enSuelo) {
        vel.y += gravedad * dt;
    }
    if (lanzado) {
        vel.x += direccion * CONTROL_AIRE * dt;
    }
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}

void Jimmy::caminar(int direccion)
{
    this->direccion = direccion;
    if (colgado || lanzado) {
        return;
    }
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
    lanzado = false;
}

void Jimmy::caer()
{
    enSuelo = false;
}

void Jimmy::colgarse()
{
    colgado = true;
    enSuelo = false;
    lanzado = false;
    vel.x = 0;
    vel.y = 0;
}

void Jimmy::soltarse(Vector2D velocidadSalida)
{
    colgado = false;
    lanzado = true;
    vel = velocidadSalida;
}

void Jimmy::reaparecer(float x, float y)
{
    pos.x = x;
    pos.y = y;
    vel.x = 0;
    vel.y = 0;
    enSuelo = false;
    colgado = false;
    lanzado = false;
}

void Jimmy::recogerPieza(float masaPieza)
{
    piezas++;
    carga += masaPieza;
}

int Jimmy::entregarPiezas()
{
    int entregadas = piezas;
    piezas = 0;
    carga = 0;
    return entregadas;
}

int Jimmy::getPiezas() const
{
    return piezas;
}

float Jimmy::masaTotal() const
{
    return masa + carga;
}

bool Jimmy::estaEnSuelo() const
{
    return enSuelo;
}

bool Jimmy::estaColgado() const
{
    return colgado;
}
