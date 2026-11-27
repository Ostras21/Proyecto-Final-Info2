#ifndef NIVELCIUDAD_H
#define NIVELCIUDAD_H

#include <QRectF>

#include "nivel.h"
#include "dificultad.h"

class Transformador;
class Ladron;
class Goddard;

// nivel 2: medellin de noche durante el corte de luz, visto desde arriba
class NivelCiudad : public Nivel
{
public:
    explicit NivelCiudad(const PerfilDificultad &perfil);

    void actualizar(float dt, const Controles &controles) override;

    const QVector<QRectF> &getEdificios() const;
    const QVector<Transformador *> &getTransformadores() const;
    const QVector<Ladron *> &getLadrones() const;
    Goddard *getGoddard() const;
    int transformadoresListos() const;
    float radioLuz() const;
    bool mostrarAvisoHora() const;
    QString getNombreDificultad() const;

private:
    void armarCiudad();
    Vector2D esquina(int columna, int fila) const;
    void moverJimmy(const Controles &controles);
    void darOrdenesLadrones();
    void frenarEnParedes(Entidad *entidad, Vector2D antes, bool &enX, bool &enY);
    bool tocaEdificio(const Entidad *entidad) const;
    void revisarTransformadores();
    void revisarLadrones();
    void revisarHoraGaviria();
    void guardarMemoriaGoddard();
    QString rutaMemoria() const;
    float distancia(const Entidad *a, const Entidad *b) const;

    PerfilDificultad perfil;
    // los edificios no se mueven ni hacen nada, por eso son solo rectangulos
    QVector<QRectF> edificios;
    QVector<Transformador *> transformadores;
    QVector<Ladron *> ladrones;
    Goddard *goddard;
    bool memoriaGuardada;
    float momentoHoraGaviria;
    bool horaAplicada;
    float tiempoAviso;
};

#endif // NIVELCIUDAD_H
