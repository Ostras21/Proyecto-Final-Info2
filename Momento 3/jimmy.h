#ifndef JIMMY_H
#define JIMMY_H

#include "entidad.h"

class Jimmy : public Entidad
{
public:
    Jimmy(float x, float y);

    void actualizar(float dt) override;

    // -1 izquierda, 0 quieto, 1 derecha
    void caminar(int direccion);
    void saltar();
    void aterrizar(float ySuelo);

    void recogerPieza();
    int getPiezas() const;
    float masaTotal() const;
    bool estaEnSuelo() const;

private:
    float masa;
    float gravedad;
    float impulso;
    float rapidez;
    int piezas;
    bool enSuelo;
};

#endif // JIMMY_H
