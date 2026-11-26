#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>

class QGraphicsScene;
class QGraphicsRectItem;
class QTimer;
class Jimmy;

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
    QGraphicsScene *escena;
    QTimer *reloj;
    Jimmy *jimmy;
    QGraphicsRectItem *dibujoJimmy;
    bool teclaIzquierda;
    bool teclaDerecha;
};

#endif // VISTAJUEGO_H
