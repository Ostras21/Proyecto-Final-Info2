#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QVector>

#include "nivel.h"

class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsLineItem;
class QGraphicsEllipseItem;
class QGraphicsPathItem;
class QGraphicsTextItem;
class QTimer;
class Juego;
class Marcador;

class VistaJuego : public QGraphicsView
{
    Q_OBJECT

public:
    explicit VistaJuego(QWidget *parent = nullptr);
    ~VistaJuego();

protected:
    void keyPressEvent(QKeyEvent *evento) override;
    void keyReleaseEvent(QKeyEvent *evento) override;

private slots:
    void avanzar();

private:
    void cargarNivel(int numero);
    void mostrarPortada();
    void animarPortada();
    QGraphicsTextItem *ponerTextoCentrado(const QString &texto, int tamano, const QColor &color,
                                          float y);
    void mostrarDificultades();
    void limpiarEscena();
    void crearDibujos();
    void crearDibujosEmbalse();
    void crearDibujosCiudad();
    void actualizarDibujos();
    void actualizarEmbalse();
    void actualizarCiudad();
    void dibujarTrayectoria();
    void actualizarMarcador(float camaraX, float camaraY);
    QColor colorDe(const QString &nombre) const;
    QColor colorDeAccion(int accion) const;

    QGraphicsScene *escena;
    QTimer *reloj;
    Juego *juego;
    Controles controles;
    // mientras esta la portada o se escoge la dificultad el juego no avanza
    bool enPortada;
    bool eligiendo;

    // un rectangulo por entidad, en el mismo orden que las tiene el nivel
    QVector<QGraphicsRectItem *> dibujos;
    QGraphicsRectItem *dibujoJimmy;
    Marcador *marcador;

    // cosas de la portada
    QVector<QGraphicsRectItem *> ventanas;
    QGraphicsTextItem *textoEmpezar;
    int cuadrosPortada;

    // cosas que solo tiene el embalse
    QVector<QGraphicsLineItem *> cables;
    // puntos que muestran por donde iria el salto en modo genio
    QVector<QGraphicsEllipseItem *> puntosSalto;
    QGraphicsRectItem *dibujoAgua;

    // cosas que solo tiene la ciudad
    QVector<QGraphicsRectItem *> barrasCarga;
    QGraphicsPathItem *oscuridad;
};

#endif // VISTAJUEGO_H
