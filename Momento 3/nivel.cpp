#include "nivel.h"
#include "jimmy.h"

Nivel::Nivel(float anchoMundo, float tiempoLimite)
{
    this->anchoMundo = anchoMundo;
    this->tiempoLimite = tiempoLimite;
    tiempo = 0;
    jimmy = nullptr;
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

float Nivel::tiempoRestante() const
{
    float falta = tiempoLimite - tiempo;
    if (falta < 0) {
        falta = 0;
    }
    return falta;
}

void Nivel::agregar(Entidad *entidad)
{
    entidades.append(entidad);
}

void Nivel::moverEntidades(float dt)
{
    tiempo += dt;
    for (int i = 0; i < entidades.size(); i++) {
        if (entidades[i]->estaActiva()) {
            entidades[i]->actualizar(dt);
        }
    }
}
