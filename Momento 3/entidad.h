#ifndef ENTIDAD_H
#define ENTIDAD_H

#include "vector2d.h"

// todo lo que aparece en el juego hereda de aqui
class Entidad
{
public:
    Entidad(float x, float y, float ancho, float alto);
    virtual ~Entidad();

    // cada entidad se mueve a su manera
    virtual void actualizar(float dt) = 0;

    bool chocaCon(const Entidad &otra) const;

    float getX() const;
    float getY() const;
    float getAncho() const;
    float getAlto() const;
    Vector2D getVelocidad() const;
    bool estaActiva() const;

    void setPosicion(float x, float y);
    void setActiva(bool valor);

protected:
    Vector2D pos;
    Vector2D vel;
    float ancho;
    float alto;
    bool activa;
};

#endif // ENTIDAD_H
