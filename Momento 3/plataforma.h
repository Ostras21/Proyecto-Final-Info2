#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include "entidad.h"

// piso fijo donde jimmy se puede parar
class Plataforma : public Entidad
{
public:
    Plataforma(float x, float y, float ancho, float alto);

    void actualizar(float dt) override;

protected:
    // para que la balsa pueda usar otro nombre
    Plataforma(const QString &nombre, float x, float y, float ancho, float alto);
};

#endif // PLATAFORMA_H
