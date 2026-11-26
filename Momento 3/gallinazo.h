#ifndef GALLINAZO_H
#define GALLINAZO_H

#include "entidad.h"

class Jimmy;

// ave que vigila una zona y se lanza en picada cuando ve a jimmy
class Gallinazo : public Entidad
{
public:
    Gallinazo(float xIzquierda, float xDerecha, float altura);

    void actualizar(float dt) override;

    void buscar(const Jimmy &jimmy);
    bool estaEnPicada() const;

private:
    enum Estado { PATRULLA, PICADA, SUBIDA };

    Estado estado;
    float xIzquierda;
    float xDerecha;
    float altura;
    float gravedad;
    float rapidez;
    float descanso;
    float yObjetivo;
    int sentido;
};

#endif // GALLINAZO_H
