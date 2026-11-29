#ifndef NIVELEMBALSE_H
#define NIVELEMBALSE_H

#include "nivel.h"

class Plataforma;
class Gancho;
class Gallinazo;

// nivel 1: el embalse de guatape que se esta secando
class NivelEmbalse : public Nivel
{
public:
    NivelEmbalse();

    void actualizar(float dt, const Controles &controles) override;

    const QVector<Gancho *> &getGanchos() const;
    const QVector<Entidad *> &getPiezas() const;
    float getYAgua() const;
    float getXCasa() const;
    float getAnchoCasa() const;
    int getPiezasEntregadas() const;
    int getPiezasTotales() const;
    int getCaidas() const;

private:
    void armarEscenario();
    void bajarAgua();
    void leerControles(const Controles &controles);
    void revisarPlataformas(float piesAntes);
    bool intentarAterrizar(Plataforma *plataforma, float piesAntes);
    void revisarGanchos(float dt);
    void revisarPiezas();
    void revisarGallinazos();
    void revisarAgua();
    void revisarEntrega();
    void caerAlAgua();

    // estas listas no son dueñas, solo sirven para no preguntar el tipo
    QVector<Plataforma *> plataformas;
    QVector<Plataforma *> balsas;
    QVector<Gancho *> ganchos;
    // las piezas del generador son entidades quietas, no necesitan clase propia
    QVector<Entidad *> piezas;
    QVector<Gallinazo *> gallinazos;
    // las que lleva encima, en el orden en que las recogio
    QVector<Entidad *> cargadas;

    Plataforma *plataformaActual;
    Gancho *ganchoActual;
    Vector2D puntoSeguro;
    float yAgua;
    float tiempoSinGancho;
    int piezasEntregadas;
    int caidas;
};

#endif // NIVELEMBALSE_H
