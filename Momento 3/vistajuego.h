#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QVector>
#include <QMap>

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
class Sprite;
class QMediaPlayer;
class QAudioOutput;
class QSoundEffect;
class Entidad;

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
    void moverFondo(float camaraX);
    void recordarEstado();
    void revisarSonidos();
    void cargarEfecto(const QString &nombre, float volumen);
    void ponerMusica(const QString &nombre);
    void pararMusica();
    void tocar(const QString &nombre);
    void actualizarCiudad();
    void dibujarTrayectoria();
    void actualizarMarcador(float camaraX, float camaraY);
    Sprite *crearSprite(Entidad *entidad, bool esCiudad);
    QColor colorDeAccion(int accion) const;

    QGraphicsScene *escena;
    QTimer *reloj;
    Juego *juego;
    Controles controles;
    // mientras esta la portada o se escoge la dificultad el juego no avanza
    bool enPortada;
    bool eligiendo;

    // un dibujo por entidad, en el mismo orden que las tiene el nivel
    QVector<QGraphicsItem *> dibujos;
    // el mismo dibujo pero como sprite, o nullptr si es una plataforma
    QVector<Sprite *> sprites;
    QVector<QPointF> desfases;
    QVector<QPointF> posAnterior;
    Sprite *spriteJimmy;
    bool mirandoIzquierda;
    Marcador *marcador;

    // musica de fondo y sonidos cortos; cada efecto se busca por su nombre
    QMediaPlayer *musica;
    QAudioOutput *salida;
    QMap<QString, QSoundEffect *> efectos;
    QString musicaActual;
    // como estaban las cosas en el cuadro anterior, para saber cuando suena algo
    int vidasAntes;
    int piezasAntes;
    float bateriaAntes;
    int encendidosAntes;
    int accionAntes;
    EstadoNivel estadoAntes;

    // cosas de la portada
    QVector<QGraphicsRectItem *> ventanas;
    QGraphicsTextItem *textoEmpezar;
    int cuadrosPortada;

    // cosas que solo tiene el embalse
    QVector<QGraphicsLineItem *> cables;
    // puntos que muestran por donde iria el salto en modo genio
    QVector<QGraphicsEllipseItem *> puntosSalto;
    QGraphicsRectItem *dibujoAgua;
    QGraphicsRectItem *fondoAgua;
    // capas del fondo
    QGraphicsRectItem *capaCielo;
    QGraphicsPixmapItem *capaPiedra;
    QGraphicsRectItem *capaOrilla;

    // cosas que solo tiene la ciudad
    QVector<QGraphicsRectItem *> barrasCarga;
    QGraphicsPathItem *oscuridad;
};

#endif // VISTAJUEGO_H
