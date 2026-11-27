#ifndef LADRON_H
#define LADRON_H

#include <QVector>

#include "entidad.h"

class Jimmy;

// ladron de cable: hace su ronda y persigue a jimmy si lo ve
class Ladron : public Entidad
{
public:
    Ladron(const QVector<Vector2D> &ruta, float vision);

    void actualizar(float dt) override;

    void mirar(const Jimmy &jimmy);
    void irA(Vector2D punto);
    void aturdir(float segundos);
    void retirarse();
    // goddard lo deja ver un momento aunque este en lo oscuro
    void descubrir(float segundos);
    void chocoConPared(bool enX, bool enY);

    bool estaAturdido() const;
    bool puedeMolestar() const;
    bool estaDescubierto() const;
    bool estaPersiguiendo() const;

private:
    QVector<Vector2D> ruta;
    int siguiente;
    float rapidez;
    float vision;
    float aturdido;
    // despues de un golpe o de robar vuelve a su ronda un rato sin molestar
    float descanso;
    float descubierto;
    bool persiguiendo;
    bool saboteando;
    Vector2D puntoJimmy;
    Vector2D puntoSabotaje;
    Vector2D destino;
    // cuando se choca con un edificio camina un rato pegado a la pared
    Vector2D desvio;
    float tiempoDesvio;
};

#endif // LADRON_H
