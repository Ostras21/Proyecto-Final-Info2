#ifndef GODDARD_H
#define GODDARD_H

#include <QVector>
#include <QString>

#include "entidad.h"

class Jimmy;
class Ladron;
class Transformador;

enum TipoEstimulo { LADRON_CERCA, TRANSFORMADOR_PENDIENTE, BATERIA_BAJA, JIMMY_ROBADO };
enum TipoAccion { SEGUIR, ALERTAR, ILUMINAR, INTERPONERSE };
const int CANTIDAD_ACCIONES = 4;

// algo que goddard noto en este momento
struct Estimulo {
    TipoEstimulo tipo;
    Vector2D posicion;
    // de 0 a 1, que tan urgente es
    float intensidad;
};

// lo que goddard resolvio hacer
struct Decision {
    TipoAccion accion;
    Vector2D objetivo;
    float puntaje;
};

// el perro robot de jimmy. nadie lo maneja: el solo mira, decide, actua y aprende
class Goddard : public Entidad
{
public:
    Goddard(float x, float y, float radio, float aprendizaje);

    void actualizar(float dt) override;

    // una vuelta completa del agente, la llama el nivel en cada cuadro
    void ciclo(const Jimmy &jimmy, const QVector<Ladron *> &ladrones,
               const QVector<Transformador *> &transformadores, float dt);

    // devuelve false si todavia no hay archivo; lanza excepcion si esta dañado
    bool cargarMemoria(const QString &ruta);
    void guardarMemoria(const QString &ruta) const;
    void olvidarTodo();

    TipoAccion getAccion() const;
    float getPeso(TipoAccion accion) const;
    float radioLuz() const;
    float peligroEn(Vector2D punto) const;

private:
    // los cuatro pasos del agente
    void percibir(const Jimmy &jimmy, const QVector<Ladron *> &ladrones,
                  const QVector<Transformador *> &transformadores);
    void razonar();
    void actuar();
    void aprender();

    float puntajeDe(TipoAccion accion, float urgencia) const;
    float distancia(Vector2D a, Vector2D b) const;

    // percepcion
    float radio;
    QVector<Estimulo> estimulos;
    Vector2D posJimmy;
    float bateriaJimmy;
    float bateriaAnterior;
    Ladron *ladronCercano;
    Vector2D posTransformador;
    bool hayTransformador;

    // razonamiento y accion
    Decision decision;
    Vector2D destino;
    float rapidez;
    float tiempoAccion;
    // despues de atravesarsele a un ladron necesita un rato para volver a hacerlo
    float cansancio;
    bool tocaDecidir;

    // aprendizaje
    float aprendizaje;
    float pesos[CANTIDAD_ACCIONES];
    QVector<QVector<float>> mapaPeligro;
    bool huboRobo;
    bool logroDistraer;
    float distanciaInicial;
};

#endif // GODDARD_H
