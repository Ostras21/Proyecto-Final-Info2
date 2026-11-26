#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QVector>

#include "nivel.h"

class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsLineItem;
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
    void crearDibujos();
    void actualizarDibujos();
    QColor colorDe(const QString &nombre) const;

    QGraphicsScene *escena;
    QTimer *reloj;
    NivelEmbalse *embalse;
    Controles controles;

    // un rectangulo por entidad, en el mismo orden que las tiene el nivel
    QVector<QGraphicsRectItem *> dibujos;
    QVector<QGraphicsLineItem *> cables;
    QGraphicsRectItem *dibujoAgua;
    QGraphicsTextItem *textoEstado;
};

#endif // VISTAJUEGO_H
