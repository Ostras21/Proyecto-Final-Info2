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
    void caer();

    void colgarse();
    void soltarse(Vector2D velocidadSalida);
    void reaparecer(float x, float y);

    void recogerPieza(float masaPieza);
    int entregarPiezas();

    int getPiezas() const;
    float masaTotal() const;
    bool estaEnSuelo() const;
    bool estaColgado() const;

private:
    float masa;
    float carga;
    float gravedad;
    float impulso;
    float rapidez;
    int piezas;
    bool enSuelo;
    bool colgado;
    // cuando sale volando de un gancho solo puede corregir un poco en el aire
    bool lanzado;
    int direccion;
};

#endif // JIMMY_H
