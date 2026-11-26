#include "vistajuego.h"
#include "jimmy.h"

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include <QTimer>

const int ANCHO_PANTALLA = 960;
const int ALTO_PANTALLA = 540;
const float Y_SUELO = 460;
// el reloj suena cada 16 ms, mas o menos 60 veces por segundo
const int MS_POR_CUADRO = 16;

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent)
{
    teclaIzquierda = false;
    teclaDerecha = false;

    escena = new QGraphicsScene(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA, this);
    escena->setBackgroundBrush(QColor(150, 200, 235));
    setScene(escena);
    setFixedSize(ANCHO_PANTALLA + 2, ALTO_PANTALLA + 2);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setWindowTitle("Jimmy Neutron y la noche mas larga de Colombia");

    // suelo provisional mientras se arma el nivel
    escena->addRect(0, Y_SUELO, ANCHO_PANTALLA, ALTO_PANTALLA - Y_SUELO,
                    QPen(Qt::NoPen), QBrush(QColor(120, 90, 60)));

    jimmy = new Jimmy(100, 300);
    // por ahora jimmy es un rectangulo, despues se cambia por el sprite
    dibujoJimmy = escena->addRect(0, 0, jimmy->getAncho(), jimmy->getAlto(),
                                  QPen(Qt::black), QBrush(QColor(200, 40, 40)));

    reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &VistaJuego::avanzar);
    reloj->start(MS_POR_CUADRO);
}

VistaJuego::~VistaJuego()
{
    delete jimmy;
}

void VistaJuego::keyPressEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    if (evento->key() == Qt::Key_Left || evento->key() == Qt::Key_A) {
        teclaIzquierda = true;
    } else if (evento->key() == Qt::Key_Right || evento->key() == Qt::Key_D) {
        teclaDerecha = true;
    } else if (evento->key() == Qt::Key_Space || evento->key() == Qt::Key_Up) {
        jimmy->saltar();
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    if (evento->key() == Qt::Key_Left || evento->key() == Qt::Key_A) {
        teclaIzquierda = false;
    } else if (evento->key() == Qt::Key_Right || evento->key() == Qt::Key_D) {
        teclaDerecha = false;
    }
}

void VistaJuego::avanzar()
{
    float dt = MS_POR_CUADRO / 1000.0f;

    int direccion = 0;
    if (teclaIzquierda) {
        direccion--;
    }
    if (teclaDerecha) {
        direccion++;
    }
    jimmy->caminar(direccion);
    jimmy->actualizar(dt);

    if (jimmy->getY() + jimmy->getAlto() >= Y_SUELO) {
        jimmy->aterrizar(Y_SUELO);
    }

    // que no se salga por los lados
    if (jimmy->getX() < 0) {
        jimmy->setPosicion(0, jimmy->getY());
    }
    if (jimmy->getX() + jimmy->getAncho() > ANCHO_PANTALLA) {
        jimmy->setPosicion(ANCHO_PANTALLA - jimmy->getAncho(), jimmy->getY());
    }

    dibujoJimmy->setPos(jimmy->getX(), jimmy->getY());
}
