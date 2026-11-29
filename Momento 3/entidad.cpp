#include "entidad.h"

Entidad::Entidad(const QString &nombre, float x, float y, float ancho, float alto)
    : nombre(nombre), pos(x, y), vel(0, 0), ancho(ancho), alto(alto), activa(true)
{
}

Entidad::~Entidad()
{
}

void Entidad::actualizar(float dt)
{
    // las cosas quietas, como las piezas del generador, no hacen nada
    (void)dt;
}

// choque entre dos rectangulos
bool Entidad::chocaCon(const Entidad &otra) const
{
    if (!activa || !otra.activa) {
        return false;
    }
    bool seCruzanEnX = pos.x < otra.pos.x + otra.ancho && pos.x + ancho > otra.pos.x;
    bool seCruzanEnY = pos.y < otra.pos.y + otra.alto && pos.y + alto > otra.pos.y;
    return seCruzanEnX && seCruzanEnY;
}

QString Entidad::getNombre() const
{
    return nombre;
}

float Entidad::getX() const
{
    return pos.x;
}

float Entidad::getY() const
{
    return pos.y;
}

float Entidad::getAncho() const
{
    return ancho;
}

float Entidad::getAlto() const
{
    return alto;
}

Vector2D Entidad::getVelocidad() const
{
    return vel;
}

bool Entidad::estaActiva() const
{
    return activa;
}

void Entidad::setPosicion(float x, float y)
{
    pos.x = x;
    pos.y = y;
}

void Entidad::setVelocidad(float vx, float vy)
{
    vel.x = vx;
    vel.y = vy;
}

void Entidad::setActiva(bool valor)
{
    activa = valor;
}
