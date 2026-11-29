#ifndef ENTIDAD_H
#define ENTIDAD_H

#include <QString>

#include "vector2d.h"

// todo lo que aparece en el juego hereda de aqui
class Entidad
{
public:
    Entidad(const QString &nombre, float x, float y, float ancho, float alto);
    virtual ~Entidad();

    // cada entidad se mueve a su manera; si no se cambia, se queda quieta
    virtual void actualizar(float dt);

    bool chocaCon(const Entidad &otra) const;

    QString getNombre() const;
    float getX() const;
    float getY() const;
    float getAncho() const;
    float getAlto() const;
    Vector2D getVelocidad() const;
    bool estaActiva() const;

    void setPosicion(float x, float y);
    void setVelocidad(float vx, float vy);
    void setActiva(bool valor);

protected:
    // el nombre le sirve a la vista para saber como dibujarla
    QString nombre;
    Vector2D pos;
    Vector2D vel;
    float ancho;
    float alto;
    bool activa;
};

#endif // ENTIDAD_H
