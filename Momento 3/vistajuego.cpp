#include "vistajuego.h"
#include "nivelembalse.h"
#include "jimmy.h"
#include "gancho.h"

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QTimer>

const int ANCHO_PANTALLA = 960;
const int ALTO_PANTALLA = 540;
// el reloj suena cada 16 ms, mas o menos 60 veces por segundo
const int MS_POR_CUADRO = 16;

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent)
{
    embalse = new NivelEmbalse();

    escena = new QGraphicsScene(0, 0, embalse->getAnchoMundo(), ALTO_PANTALLA, this);
    escena->setBackgroundBrush(QColor(150, 200, 235));
    setScene(escena);
    setSceneRect(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);
    setFixedSize(ANCHO_PANTALLA + 2, ALTO_PANTALLA + 2);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setWindowTitle("Jimmy Neutron y la noche mas larga de Colombia");

    crearDibujos();

    reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &VistaJuego::avanzar);
    reloj->start(MS_POR_CUADRO);
}

VistaJuego::~VistaJuego()
{
    delete embalse;
}

void VistaJuego::crearDibujos()
{
    // casa de maquinas, donde se entregan las piezas
    escena->addRect(embalse->getXCasa(), 260, embalse->getAnchoCasa(), 120,
                    QPen(Qt::black), QBrush(QColor(170, 170, 160)));

    // por ahora todo son rectangulos, despues se cambian por los sprites
    const QVector<Entidad *> &entidades = embalse->getEntidades();
    for (int i = 0; i < entidades.size(); i++) {
        Entidad *entidad = entidades[i];
        QGraphicsRectItem *dibujo = escena->addRect(0, 0, entidad->getAncho(), entidad->getAlto(),
                                                    QPen(Qt::black),
                                                    QBrush(colorDe(entidad->getNombre())));
        dibujos.append(dibujo);
    }

    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        cables.append(escena->addLine(0, 0, 0, 0, QPen(QColor(60, 60, 60), 3)));
    }

    // el agua va por delante y medio transparente
    dibujoAgua = escena->addRect(0, 0, embalse->getAnchoMundo(), ALTO_PANTALLA,
                                 QPen(Qt::NoPen), QBrush(QColor(40, 110, 190, 150)));
    dibujoAgua->setZValue(5);

    textoEstado = escena->addText("");
    textoEstado->setDefaultTextColor(Qt::black);
    textoEstado->setZValue(10);
    QFont letra = textoEstado->font();
    letra.setPointSize(13);
    letra.setBold(true);
    textoEstado->setFont(letra);

    actualizarDibujos();
}

QColor VistaJuego::colorDe(const QString &nombre) const
{
    if (nombre == "jimmy") {
        return QColor(200, 40, 40);
    }
    if (nombre == "plataforma") {
        return QColor(120, 90, 60);
    }
    if (nombre == "balsa") {
        return QColor(190, 150, 90);
    }
    if (nombre == "gancho") {
        return QColor(90, 90, 95);
    }
    // las piezas del generador
    return QColor(240, 200, 40);
}

void VistaJuego::keyPressEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    if (evento->key() == Qt::Key_Left || evento->key() == Qt::Key_A) {
        controles.izquierda = true;
    } else if (evento->key() == Qt::Key_Right || evento->key() == Qt::Key_D) {
        controles.derecha = true;
    } else if (evento->key() == Qt::Key_Space || evento->key() == Qt::Key_Up) {
        controles.saltar = true;
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    if (evento->key() == Qt::Key_Left || evento->key() == Qt::Key_A) {
        controles.izquierda = false;
    } else if (evento->key() == Qt::Key_Right || evento->key() == Qt::Key_D) {
        controles.derecha = false;
    }
}

void VistaJuego::avanzar()
{
    float dt = MS_POR_CUADRO / 1000.0f;
    embalse->actualizar(dt, controles);
    // el salto solo cuenta una vez por cada vez que se oprime
    controles.saltar = false;

    actualizarDibujos();
}

void VistaJuego::actualizarDibujos()
{
    const QVector<Entidad *> &entidades = embalse->getEntidades();
    for (int i = 0; i < entidades.size(); i++) {
        dibujos[i]->setPos(entidades[i]->getX(), entidades[i]->getY());
        dibujos[i]->setVisible(entidades[i]->estaActiva());
    }

    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        Vector2D pivote = ganchos[i]->getPivote();
        Vector2D punta = ganchos[i]->getPunta();
        cables[i]->setLine(pivote.x, pivote.y, punta.x, punta.y);
    }

    float yAgua = embalse->getYAgua();
    dibujoAgua->setRect(0, yAgua, embalse->getAnchoMundo(), ALTO_PANTALLA - yAgua);

    // la camara sigue a jimmy sin salirse del mundo
    Jimmy *jimmy = embalse->getJimmy();
    float camara = jimmy->getX() + jimmy->getAncho() / 2 - ANCHO_PANTALLA / 2;
    if (camara < 0) {
        camara = 0;
    }
    if (camara > embalse->getAnchoMundo() - ANCHO_PANTALLA) {
        camara = embalse->getAnchoMundo() - ANCHO_PANTALLA;
    }
    setSceneRect(camara, 0, ANCHO_PANTALLA, ALTO_PANTALLA);

    int segundos = int(embalse->tiempoRestante());
    QString reloj = QString("%1:%2").arg(segundos / 60).arg(segundos % 60, 2, 10, QChar('0'));
    textoEstado->setPlainText(QString("Tiempo %1    Cargando %2    Entregadas %3 de %4")
                                  .arg(reloj)
                                  .arg(jimmy->getPiezas())
                                  .arg(embalse->getPiezasEntregadas())
                                  .arg(embalse->getPiezasTotales()));
    textoEstado->setPos(camara + 10, 8);
}
