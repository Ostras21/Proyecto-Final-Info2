#ifndef PIEZA_H
#define PIEZA_H

#include "entidad.h"

// una de las partes del generador que hay que recoger
class Pieza : public Entidad
{
public:
    Pieza(const QString &nombre, float x, float y);

    void actualizar(float dt) override;

    float getMasa() const;

private:
    float masa;
    float yInicial;
    float tiempo;
};

#endif // PIEZA_H
