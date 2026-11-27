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
    bool genio = false;
};

enum EstadoNivel { JUGANDO, GANADO, PERDIDO };

class Nivel
{
public:
    Nivel(float anchoMundo, float altoMundo, float tiempoLimite);
    virtual ~Nivel();

    virtual void actualizar(float dt, const Controles &controles) = 0;

    const QVector<Entidad *> &getEntidades() const;
    Jimmy *getJimmy() const;
    float getAnchoMundo() const;
    float getAltoMundo() const;
    float tiempoRestante() const;
    EstadoNivel getEstado() const;

protected:
    void agregar(Entidad *entidad);
    void moverEntidades(float dt, float factorMundo);

    // el nivel es el dueño de todas sus entidades
    QVector<Entidad *> entidades;
    Jimmy *jimmy;
    float anchoMundo;
    float altoMundo;
    float tiempoLimite;
    float tiempo;
    EstadoNivel estado;
};

#endif // NIVEL_H
