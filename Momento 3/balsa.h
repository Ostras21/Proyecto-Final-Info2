#ifndef BALSA_H
#define BALSA_H

#include "plataforma.h"

// plataforma que flota y se hunde un poco cuando le caen encima
class Balsa : public Plataforma
{
public:
    Balsa(float x, float yEquilibrio);

    void actualizar(float dt) override;

    void recibirGolpe(float masaQueCae, float velocidadCaida);
    void setEquilibrio(float y);
    float getHundimiento() const;

private:
    float yEquilibrio;
    float masa;
    float rigidez;
    float amortiguamiento;
    float amplitud;
    float tiempoGolpe;
    float hundimiento;
};

#endif // BALSA_H
