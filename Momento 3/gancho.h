#ifndef GANCHO_H
#define GANCHO_H

#include "entidad.h"

// gancho de grua que cuelga de un cable y se mueve como pendulo
class Gancho : public Entidad
{
public:
    Gancho(float xPivote, float yPivote, float largo, float anguloInicial);

    void actualizar(float dt) override;

    // -1 o 1, es jimmy columpiandose
    void empujar(int direccion);
    void recibirImpulso(float velocidadX);

    Vector2D getPivote() const;
    Vector2D getPunta() const;
    Vector2D velocidadPunta() const;

private:
    Vector2D pivote;
    float largo;
    float gravedad;
    float friccion;
    // angulo medido desde la vertical, en radianes
    float angulo;
    float velAngular;
    float empuje;
};

#endif // GANCHO_H
