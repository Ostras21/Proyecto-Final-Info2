#ifndef NIVEL_H
#define NIVEL_H

#include <QVector>

#include "entidad.h"

class Jimmy;

// lo que el jugador tiene oprimido en este momento
struct Controles {
    bool izquierda = false;
    bool derecha = false;
    bool arriba = false;
    bool abajo = false;
    bool saltar = false;
};

class Nivel
{
public:
    Nivel(float anchoMundo, float tiempoLimite);
    virtual ~Nivel();

    virtual void actualizar(float dt, const Controles &controles) = 0;

    const QVector<Entidad *> &getEntidades() const;
    Jimmy *getJimmy() const;
    float getAnchoMundo() const;
    float tiempoRestante() const;

protected:
    void agregar(Entidad *entidad);
    void moverEntidades(float dt);

    // el nivel es el dueño de todas sus entidades
    QVector<Entidad *> entidades;
    Jimmy *jimmy;
    float anchoMundo;
    float tiempoLimite;
    float tiempo;
};

#endif // NIVEL_H
