#ifndef TRANSFORMADOR_H
#define TRANSFORMADOR_H

#include "entidad.h"

// transformador dañado que se va cargando como un capacitor mientras jimmy esta cerca
class Transformador : public Entidad
{
public:
    Transformador(float x, float y, float tiempoDescarga);

    void actualizar(float dt) override;

    void conectar(bool jimmyCerca);
    void interrumpir(float segundos);

    float porcentaje() const;
    bool estaCargando() const;
    bool estaListo() const;

private:
    float voltaje;
    float voltajeFinal;
    float resistencia;
    float capacitancia;
    float tiempoDescarga;
    float bloqueo;
    bool conectado;
    bool listo;
};

#endif // TRANSFORMADOR_H
