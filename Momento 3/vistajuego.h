#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QVector>

#include "nivel.h"

class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsLineItem;
class QGraphicsEllipseItem;
class QGraphicsTextItem;
class QTimer;
class NivelEmbalse;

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
    void cargarNivel();
    void crearDibujos();
    void actualizarDibujos();
    void dibujarTrayectoria();
    void actualizarTextos(float camara);
    QColor colorDe(const QString &nombre) const;

    QGraphicsScene *escena;
    QTimer *reloj;
    NivelEmbalse *embalse;
    Controles controles;

    // un rectangulo por entidad, en el mismo orden que las tiene el nivel
    QVector<QGraphicsRectItem *> dibujos;
    QVector<QGraphicsLineItem *> cables;
    // puntos que muestran por donde iria el salto en modo genio
    QVector<QGraphicsEllipseItem *> puntosSalto;
    QGraphicsRectItem *dibujoJimmy;
    QGraphicsRectItem *dibujoAgua;
    QGraphicsTextItem *textoEstado;
    QGraphicsTextItem *textoFinal;
};

#endif // VISTAJUEGO_H
