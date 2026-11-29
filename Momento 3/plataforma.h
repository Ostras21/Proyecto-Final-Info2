#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include "entidad.h"

// piso donde jimmy se puede parar
// puede ser fija o una balsa que flota y se hunde un poco cuando le caen encima
class Plataforma : public Entidad
{
public:
    // plataforma fija
    Plataforma(float x, float y, float ancho, float alto);
    // balsa: solo necesita donde va y a que altura flota
    Plataforma(float x, float yEquilibrio);

    void actualizar(float dt) override;

    void recibirGolpe(float masaQueCae, float velocidadCaida);
    void setEquilibrio(float y);
    float getHundimiento() const;

private:
    bool flota;
    float yEquilibrio;
    float masa;
    float rigidez;
    float amortiguamiento;
    float amplitud;
    float tiempoGolpe;
    float hundimiento;
};

#endif // PLATAFORMA_H
