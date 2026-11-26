#include "vistajuego.h"
#include "nivelembalse.h"
#include "jimmy.h"
#include "gancho.h"

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QTimer>

const int ANCHO_PANTALLA = 960;
const int ALTO_PANTALLA = 540;
// el reloj suena cada 16 ms, mas o menos 60 veces por segundo
const int MS_POR_CUADRO = 16;
const int PUNTOS_TRAYECTORIA = 14;

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent)
{
    embalse = nullptr;

    escena = new QGraphicsScene(this);
    escena->setBackgroundBrush(QColor(150, 200, 235));
    setScene(escena);
    setFixedSize(ANCHO_PANTALLA + 2, ALTO_PANTALLA + 2);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setWindowTitle("Jimmy Neutron y la noche mas larga de Colombia");

    cargarNivel();

    reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &VistaJuego::avanzar);
    reloj->start(MS_POR_CUADRO);
}

VistaJuego::~VistaJuego()
{
    delete embalse;
}

void VistaJuego::cargarNivel()
{
    // se borra el nivel viejo con todo lo suyo y se arma uno nuevo
    delete embalse;
    escena->clear();
    dibujos.clear();
    cables.clear();
    puntosSalto.clear();

    embalse = new NivelEmbalse();
    escena->setSceneRect(0, 0, embalse->getAnchoMundo(), ALTO_PANTALLA);
    controles = Controles();
    crearDibujos();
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
        if (entidad == embalse->getJimmy()) {
            dibujoJimmy = dibujo;
        }
    }

    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        cables.append(escena->addLine(0, 0, 0, 0, QPen(QColor(60, 60, 60), 3)));
    }

    for (int i = 0; i < PUNTOS_TRAYECTORIA; i++) {
        QGraphicsEllipseItem *punto = escena->addEllipse(-3, -3, 6, 6, QPen(Qt::NoPen),
                                                         QBrush(Qt::white));
        punto->setZValue(8);
        puntosSalto.append(punto);
    }

    // el agua va por delante y medio transparente
    dibujoAgua = escena->addRect(0, 0, embalse->getAnchoMundo(), ALTO_PANTALLA,
                                 QPen(Qt::NoPen), QBrush(QColor(40, 110, 190, 150)));
    dibujoAgua->setZValue(5);

    QFont letra;
    letra.setPointSize(13);
    letra.setBold(true);

    textoEstado = escena->addText("");
    textoEstado->setDefaultTextColor(Qt::black);
    textoEstado->setFont(letra);
    textoEstado->setZValue(10);

    letra.setPointSize(22);
    textoFinal = escena->addText("");
    textoFinal->setDefaultTextColor(Qt::black);
    textoFinal->setFont(letra);
    textoFinal->setZValue(10);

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
    if (nombre == "gallinazo") {
        return QColor(30, 30, 30);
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
    } else if (evento->key() == Qt::Key_G) {
        controles.genio = true;
    } else if (evento->key() == Qt::Key_R && embalse->getEstado() != JUGANDO) {
        cargarNivel();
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
    // saltar y genio solo cuentan una vez por cada vez que se oprimen
    controles.saltar = false;
    controles.genio = false;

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

    // jimmy cambia de color segun como este
    Jimmy *jimmy = embalse->getJimmy();
    if (jimmy->enModoGenio()) {
        dibujoJimmy->setBrush(QColor(60, 140, 230));
    } else if (jimmy->conDolorDeCabeza()) {
        dibujoJimmy->setBrush(QColor(140, 70, 150));
    } else {
        dibujoJimmy->setBrush(colorDe("jimmy"));
    }
    // recien golpeado se ve medio transparente
    if (jimmy->esInmune()) {
        dibujoJimmy->setOpacity(0.5);
    } else {
        dibujoJimmy->setOpacity(1);
    }

    dibujarTrayectoria();

    // la camara sigue a jimmy sin salirse del mundo
    float camara = jimmy->getX() + jimmy->getAncho() / 2 - ANCHO_PANTALLA / 2;
    if (camara < 0) {
        camara = 0;
    }
    if (camara > embalse->getAnchoMundo() - ANCHO_PANTALLA) {
        camara = embalse->getAnchoMundo() - ANCHO_PANTALLA;
    }
    setSceneRect(camara, 0, ANCHO_PANTALLA, ALTO_PANTALLA);

    actualizarTextos(camara);
}

void VistaJuego::dibujarTrayectoria()
{
    Jimmy *jimmy = embalse->getJimmy();
    bool mostrar = jimmy->enModoGenio() && jimmy->estaEnSuelo();

    // se calcula con las mismas ecuaciones del salto
    float x0 = jimmy->getX() + jimmy->getAncho() / 2;
    float y0 = jimmy->getY() + jimmy->getAlto();
    float vx = 0;
    if (controles.izquierda) {
        vx -= jimmy->rapidezActual();
    }
    if (controles.derecha) {
        vx += jimmy->rapidezActual();
    }
    float vy = -jimmy->velocidadSalto();

    for (int i = 0; i < puntosSalto.size(); i++) {
        float t = 0.06f * (i + 1);
        float x = x0 + vx * t;
        float y = y0 + vy * t + 0.5f * jimmy->getGravedad() * t * t;
        puntosSalto[i]->setPos(x, y);
        puntosSalto[i]->setVisible(mostrar);
    }
}

void VistaJuego::actualizarTextos(float camara)
{
    Jimmy *jimmy = embalse->getJimmy();

    int segundos = int(embalse->tiempoRestante());
    QString tiempo = QString("%1:%2").arg(segundos / 60).arg(segundos % 60, 2, 10, QChar('0'));

    QString genio = "espera";
    if (jimmy->enModoGenio()) {
        genio = "activo";
    } else if (jimmy->conDolorDeCabeza()) {
        genio = "dolor de cabeza";
    } else if (jimmy->genioListo()) {
        genio = "listo (G)";
    }

    textoEstado->setPlainText(QString("Tiempo %1    Vidas %2    Cargando %3    Entregadas %4 de %5    Genio: %6")
                                  .arg(tiempo)
                                  .arg(jimmy->getVidas())
                                  .arg(jimmy->getPiezas())
                                  .arg(embalse->getPiezasEntregadas())
                                  .arg(embalse->getPiezasTotales())
                                  .arg(genio));
    textoEstado->setPos(camara + 10, 8);

    if (embalse->getEstado() == GANADO) {
        textoFinal->setPlainText("El generador quedo armado\nR para volver a jugar");
    } else if (embalse->getEstado() == PERDIDO) {
        textoFinal->setPlainText("La central se apago\nR para intentarlo otra vez");
    } else {
        textoFinal->setPlainText("");
    }
    textoFinal->setPos(camara + 290, 200);
}
