#include "nivel.h"
#include "jimmy.h"

Nivel::Nivel(float anchoMundo, float altoMundo, float tiempoLimite)
{
    this->anchoMundo = anchoMundo;
    this->altoMundo = altoMundo;
    this->tiempoLimite = tiempoLimite;
    tiempo = 0;
    jimmy = nullptr;
    estado = JUGANDO;
}

Nivel::~Nivel()
{
    for (int i = 0; i < entidades.size(); i++) {
        delete entidades[i];
    }
    entidades.clear();
}

const QVector<Entidad *> &Nivel::getEntidades() const
{
    return entidades;
}

Jimmy *Nivel::getJimmy() const
{
    return jimmy;
}

float Nivel::getAnchoMundo() const
{
    return anchoMundo;
}

float Nivel::getAltoMundo() const
{
    return altoMundo;
}

float Nivel::tiempoRestante() const
{
    float falta = tiempoLimite - tiempo;
    if (falta < 0) {
        falta = 0;
    }
    return falta;
}

EstadoNivel Nivel::getEstado() const
{
    return estado;
}

void Nivel::agregar(Entidad *entidad)
{
    entidades.append(entidad);
}

void Nivel::moverEntidades(float dt, float factorMundo)
{
    tiempo += dt;
    for (int i = 0; i < entidades.size(); i++) {
        if (!entidades[i]->estaActiva()) {
            continue;
        }
        // jimmy siempre va a velocidad normal, el resto puede ir mas lento
        if (entidades[i] == jimmy) {
            entidades[i]->actualizar(dt);
        } else {
            entidades[i]->actualizar(dt * factorMundo);
        }
    }
}
