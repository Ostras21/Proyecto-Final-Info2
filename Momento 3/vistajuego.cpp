#include "vistajuego.h"
#include "juego.h"
#include "marcador.h"
#include "nivelembalse.h"
#include "nivelciudad.h"
#include "jimmy.h"
#include "gancho.h"
#include "transformador.h"
#include "ladron.h"
#include "goddard.h"

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsLineItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsTextItem>
#include <QPainterPath>
#include <QPolygonF>
#include <QLinearGradient>
#include <QRandomGenerator>
#include <QKeyEvent>
#include <QMessageBox>
#include <QTimer>
#include <stdexcept>

const int ANCHO_PANTALLA = 960;
const int ALTO_PANTALLA = 540;
// el reloj suena cada 16 ms, mas o menos 60 veces por segundo
const int MS_POR_CUADRO = 16;
const int PUNTOS_TRAYECTORIA = 14;
const float ANCHO_BARRA = 44;
// lo que alumbra un transformador ya arreglado
const float LUZ_TRANSFORMADOR = 170;
// en la ciudad la camara puede subir un poco mas para que el marcador no tape la calle de arriba
const float MARGEN_MARCADOR = 60;

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent)
{
    juego = new Juego();
    enPortada = false;
    eligiendo = false;
    textoEmpezar = nullptr;
    cuadrosPortada = 0;

    escena = new QGraphicsScene(this);
    setScene(escena);
    setFixedSize(ANCHO_PANTALLA + 2, ALTO_PANTALLA + 2);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setWindowTitle("Jimmy Neutron y la noche mas larga de Colombia");

    mostrarPortada();

    reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &VistaJuego::avanzar);
    reloj->start(MS_POR_CUADRO);
}

VistaJuego::~VistaJuego()
{
    delete juego;
}

void VistaJuego::cargarNivel(int numero)
{
    try {
        juego->iniciarNivel(numero);
    } catch (const std::exception &error) {
        // si el nivel no se pudo armar se avisa y se sigue con el que estaba
        QMessageBox::critical(this, "No se pudo cargar el nivel", error.what());
        return;
    }

    // se borran los dibujos del nivel anterior y se hacen los del nuevo
    limpiarEscena();

    Nivel *nivel = juego->getNivel();
    escena->setSceneRect(0, 0, nivel->getAnchoMundo(), nivel->getAltoMundo());
    controles = Controles();
    crearDibujos();
}

void VistaJuego::limpiarEscena()
{
    escena->clear();
    dibujos.clear();
    cables.clear();
    puntosSalto.clear();
    barrasCarga.clear();
    ventanas.clear();
    textoEmpezar = nullptr;
    dibujoAgua = nullptr;
    oscuridad = nullptr;
    marcador = nullptr;
}

QGraphicsTextItem *VistaJuego::ponerTextoCentrado(const QString &texto, int tamano,
                                                  const QColor &color, float y)
{
    QFont letra;
    letra.setBold(true);
    letra.setPointSize(tamano);
    QGraphicsTextItem *item = escena->addText(texto, letra);
    item->setDefaultTextColor(color);
    item->setPos((ANCHO_PANTALLA - item->boundingRect().width()) / 2, y);
    return item;
}

void VistaJuego::mostrarPortada()
{
    // pantalla de bienvenida: medellin de noche quedandose sin luz
    enPortada = true;
    limpiarEscena();
    escena->setSceneRect(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);
    setSceneRect(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);

    QLinearGradient cielo(0, 0, 0, ALTO_PANTALLA);
    cielo.setColorAt(0, QColor(8, 10, 30));
    cielo.setColorAt(1, QColor(45, 35, 75));
    escena->setBackgroundBrush(cielo);

    QRandomGenerator *azar = QRandomGenerator::global();

    // estrellas
    for (int i = 0; i < 70; i++) {
        float lado = 1 + azar->bounded(3);
        escena->addEllipse(azar->bounded(ANCHO_PANTALLA), azar->bounded(330), lado, lado,
                           QPen(Qt::NoPen), QBrush(QColor(255, 255, 255, 120 + azar->bounded(120))));
    }
    // la luna
    escena->addEllipse(790, 50, 64, 64, QPen(Qt::NoPen), QBrush(QColor(240, 236, 205)));

    // las montañas del valle al fondo
    QPolygonF montanas;
    montanas << QPointF(0, 420) << QPointF(120, 330) << QPointF(260, 390) << QPointF(400, 300)
             << QPointF(560, 380) << QPointF(700, 310) << QPointF(860, 370) << QPointF(960, 320)
             << QPointF(960, 540) << QPointF(0, 540);
    escena->addPolygon(montanas, QPen(Qt::NoPen), QBrush(QColor(22, 22, 44)));

    // edificios con sus ventanas, casi todas apagadas
    float x = 0;
    while (x < ANCHO_PANTALLA) {
        float ancho = 50 + azar->bounded(50);
        float alto = 70 + azar->bounded(110);
        float y = ALTO_PANTALLA - alto;
        escena->addRect(x, y, ancho, alto, QPen(Qt::NoPen), QBrush(QColor(10, 10, 22)));
        for (float vy = y + 12; vy < ALTO_PANTALLA - 16; vy += 22) {
            for (float vx = x + 9; vx < x + ancho - 14; vx += 18) {
                ventanas.append(escena->addRect(vx, vy, 8, 11, QPen(Qt::NoPen),
                                                QBrush(QColor(28, 28, 46))));
            }
        }
        x += ancho + 4;
    }

    ponerTextoCentrado("JIMMY NEUTRON", 40, QColor(250, 205, 50), 70);
    ponerTextoCentrado("y la noche mas larga de Colombia", 20, Qt::white, 145);
    ponerTextoCentrado("Antioquia, 1992. Los embalses se secaron y el pais se quedo sin luz.", 11,
                       QColor(190, 195, 215), 200);
    textoEmpezar = ponerTextoCentrado("Oprime ESPACIO para empezar", 15, QColor(250, 205, 50), 265);
}

void VistaJuego::animarPortada()
{
    cuadrosPortada++;

    // el letrero de empezar titila
    textoEmpezar->setVisible((cuadrosPortada / 35) % 2 == 0);

    // de vez en cuando se prende una ventana y al rato se le va la luz
    if (cuadrosPortada % 8 == 0 && !ventanas.isEmpty()) {
        QRandomGenerator *azar = QRandomGenerator::global();
        QGraphicsRectItem *ventana = ventanas[azar->bounded(int(ventanas.size()))];
        if (azar->bounded(100) < 30) {
            ventana->setBrush(QColor(250, 205, 50));
        } else {
            ventana->setBrush(QColor(28, 28, 46));
        }
    }
}

void VistaJuego::mostrarDificultades()
{
    // pantalla que sale antes de entrar a la ciudad
    eligiendo = true;
    limpiarEscena();
    escena->setSceneRect(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);
    setSceneRect(0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);
    escena->setBackgroundBrush(QColor(15, 15, 30));

    QFont letra;
    letra.setBold(true);

    letra.setPointSize(24);
    QGraphicsTextItem *titulo = escena->addText("Medellin a oscuras", letra);
    titulo->setDefaultTextColor(QColor(250, 210, 40));
    titulo->setPos(80, 50);

    letra.setPointSize(14);
    QGraphicsTextItem *pregunta = escena->addText("Escoge la dificultad con el teclado", letra);
    pregunta->setDefaultTextColor(Qt::white);
    pregunta->setPos(80, 110);

    QString nombres[3] = {"1   Facil", "2   Normal", "3   Dificil"};
    QString detalles[3] = {
        "Los ladrones ven poco, la patineta frena rapido y los\n"
        "transformadores aguantan la carga un buen rato.",
        "Los ladrones ven mas lejos, la patineta resbala y los\n"
        "transformadores se descargan mas rapido.",
        "El ladron mas cercano va a dañar el transformador que estes\n"
        "cargando. La patineta casi no frena."
    };

    for (int i = 0; i < 3; i++) {
        float y = 180 + i * 105;
        escena->addRect(80, y, 800, 90, QPen(QColor(250, 210, 40)), QBrush(QColor(35, 35, 60)));

        letra.setPointSize(16);
        QGraphicsTextItem *nombre = escena->addText(nombres[i], letra);
        nombre->setDefaultTextColor(QColor(250, 210, 40));
        nombre->setPos(100, y + 6);

        letra.setPointSize(11);
        QGraphicsTextItem *detalle = escena->addText(detalles[i], letra);
        detalle->setDefaultTextColor(Qt::white);
        detalle->setPos(290, y + 20);
    }
}

void VistaJuego::crearDibujos()
{
    if (juego->getEmbalse() != nullptr) {
        crearDibujosEmbalse();
    } else {
        crearDibujosCiudad();
    }

    // por ahora todo son rectangulos, despues se cambian por los sprites
    Nivel *nivel = juego->getNivel();
    const QVector<Entidad *> &entidades = nivel->getEntidades();
    for (int i = 0; i < entidades.size(); i++) {
        Entidad *entidad = entidades[i];
        QGraphicsRectItem *dibujo = escena->addRect(0, 0, entidad->getAncho(), entidad->getAlto(),
                                                    QPen(Qt::black),
                                                    QBrush(colorDe(entidad->getNombre())));
        dibujos.append(dibujo);
        if (entidad == nivel->getJimmy()) {
            dibujoJimmy = dibujo;
        }
    }

    // el marcador va por encima de todo y se mueve con la camara
    marcador = new Marcador();
    marcador->setZValue(10);
    escena->addItem(marcador);

    actualizarDibujos();
}

void VistaJuego::crearDibujosEmbalse()
{
    NivelEmbalse *embalse = juego->getEmbalse();
    escena->setBackgroundBrush(QColor(150, 200, 235));

    // casa de maquinas, donde se entregan las piezas
    escena->addRect(embalse->getXCasa(), 260, embalse->getAnchoCasa(), 120,
                    QPen(Qt::black), QBrush(QColor(170, 170, 160)));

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
}

void VistaJuego::crearDibujosCiudad()
{
    NivelCiudad *ciudad = juego->getCiudad();
    // el fondo son las calles
    escena->setBackgroundBrush(QColor(70, 70, 75));

    const QVector<QRectF> &edificios = ciudad->getEdificios();
    for (int i = 0; i < edificios.size(); i++) {
        escena->addRect(edificios[i], QPen(Qt::black), QBrush(QColor(125, 105, 95)));
    }

    // una barra encima de cada transformador para ver como va la carga
    const QVector<Transformador *> &transformadores = ciudad->getTransformadores();
    for (int i = 0; i < transformadores.size(); i++) {
        float x = transformadores[i]->getX() - 4;
        float y = transformadores[i]->getY() - 12;
        escena->addRect(x, y, ANCHO_BARRA, 6, QPen(Qt::black), QBrush(QColor(40, 40, 40)));
        QGraphicsRectItem *barra = escena->addRect(x, y, 0, 6, QPen(Qt::NoPen),
                                                   QBrush(QColor(250, 210, 40)));
        barra->setZValue(1);
        barrasCarga.append(barra);
    }

    // todo lo que no este alumbrado queda tapado
    oscuridad = escena->addPath(QPainterPath(), QPen(Qt::NoPen), QBrush(QColor(0, 0, 10, 240)));
    oscuridad->setZValue(6);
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
    if (nombre == "transformador") {
        return QColor(130, 140, 150);
    }
    if (nombre == "ladron") {
        return QColor(40, 110, 60);
    }
    if (nombre == "goddard") {
        return QColor(190, 195, 205);
    }
    // las piezas del generador
    return QColor(240, 200, 40);
}

QColor VistaJuego::colorDeAccion(int accion) const
{
    // goddard cambia de color segun lo que decidio hacer
    if (accion == ALERTAR) {
        return QColor(235, 70, 60);
    }
    if (accion == ILUMINAR) {
        return QColor(250, 205, 50);
    }
    if (accion == INTERPONERSE) {
        return QColor(240, 140, 40);
    }
    return QColor(90, 205, 110);
}

void VistaJuego::keyPressEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    int tecla = evento->key();

    if (enPortada) {
        if (tecla == Qt::Key_Space) {
            enPortada = false;
            cargarNivel(1);
        }
        return;
    }

    if (eligiendo) {
        // en la pantalla de dificultad solo sirven el 1, el 2 y el 3
        if (tecla == Qt::Key_1 || tecla == Qt::Key_2 || tecla == Qt::Key_3) {
            juego->setDificultad(tecla - Qt::Key_0);
            eligiendo = false;
            cargarNivel(2);
        }
        return;
    }

    EstadoNivel estado = juego->getNivel()->getEstado();

    if (tecla == Qt::Key_Left || tecla == Qt::Key_A) {
        controles.izquierda = true;
    } else if (tecla == Qt::Key_Right || tecla == Qt::Key_D) {
        controles.derecha = true;
    } else if (tecla == Qt::Key_Up || tecla == Qt::Key_W) {
        // en el embalse arriba es saltar, en la ciudad es moverse
        controles.arriba = true;
        controles.saltar = true;
    } else if (tecla == Qt::Key_Down || tecla == Qt::Key_S) {
        controles.abajo = true;
    } else if (tecla == Qt::Key_Space) {
        controles.saltar = true;
    } else if (tecla == Qt::Key_G) {
        controles.genio = true;
    } else if (tecla == Qt::Key_R && estado != JUGANDO) {
        cargarNivel(juego->getNumeroNivel());
    } else if ((tecla == Qt::Key_Return || tecla == Qt::Key_Enter) && estado != JUGANDO) {
        if (juego->getNumeroNivel() == 1 && estado == GANADO) {
            // gano el embalse: antes de la ciudad se escoge la dificultad
            mostrarDificultades();
        } else if (juego->getNumeroNivel() == 2 && estado == GANADO) {
            cargarNivel(1);
        } else if (juego->getNumeroNivel() == 2) {
            // perdio en la ciudad y quiere probar con otra dificultad
            mostrarDificultades();
        }
    } else if (tecla == Qt::Key_N) {
        // atajo para probar la ciudad sin pasar el embalse, se quita al final
        mostrarDificultades();
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat()) {
        return;
    }
    int tecla = evento->key();
    if (tecla == Qt::Key_Left || tecla == Qt::Key_A) {
        controles.izquierda = false;
    } else if (tecla == Qt::Key_Right || tecla == Qt::Key_D) {
        controles.derecha = false;
    } else if (tecla == Qt::Key_Up || tecla == Qt::Key_W) {
        controles.arriba = false;
    } else if (tecla == Qt::Key_Down || tecla == Qt::Key_S) {
        controles.abajo = false;
    }
}

void VistaJuego::avanzar()
{
    if (enPortada) {
        animarPortada();
        return;
    }
    if (eligiendo) {
        return;
    }
    float dt = MS_POR_CUADRO / 1000.0f;
    juego->actualizar(dt, controles);
    // saltar y genio solo cuentan una vez por cada vez que se oprimen
    controles.saltar = false;
    controles.genio = false;

    actualizarDibujos();
}

void VistaJuego::actualizarDibujos()
{
    Nivel *nivel = juego->getNivel();
    const QVector<Entidad *> &entidades = nivel->getEntidades();
    for (int i = 0; i < entidades.size(); i++) {
        dibujos[i]->setPos(entidades[i]->getX(), entidades[i]->getY());
        dibujos[i]->setVisible(entidades[i]->estaActiva());
    }

    // jimmy cambia de color segun como este
    Jimmy *jimmy = nivel->getJimmy();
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

    if (juego->getEmbalse() != nullptr) {
        actualizarEmbalse();
    } else {
        actualizarCiudad();
    }

    // la camara sigue a jimmy sin salirse del mundo
    float camaraX = jimmy->getX() + jimmy->getAncho() / 2 - ANCHO_PANTALLA / 2;
    float camaraY = jimmy->getY() + jimmy->getAlto() / 2 - ALTO_PANTALLA / 2;
    if (camaraX < 0) {
        camaraX = 0;
    }
    if (camaraX > nivel->getAnchoMundo() - ANCHO_PANTALLA) {
        camaraX = nivel->getAnchoMundo() - ANCHO_PANTALLA;
    }
    float topeArriba = 0;
    if (juego->getCiudad() != nullptr) {
        topeArriba = -MARGEN_MARCADOR;
    }
    if (camaraY < topeArriba) {
        camaraY = topeArriba;
    }
    if (camaraY > nivel->getAltoMundo() - ALTO_PANTALLA) {
        camaraY = nivel->getAltoMundo() - ALTO_PANTALLA;
    }
    setSceneRect(camaraX, camaraY, ANCHO_PANTALLA, ALTO_PANTALLA);

    actualizarMarcador(camaraX, camaraY);
}

void VistaJuego::actualizarEmbalse()
{
    NivelEmbalse *embalse = juego->getEmbalse();

    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        Vector2D pivote = ganchos[i]->getPivote();
        Vector2D punta = ganchos[i]->getPunta();
        cables[i]->setLine(pivote.x, pivote.y, punta.x, punta.y);
    }

    float yAgua = embalse->getYAgua();
    dibujoAgua->setRect(0, yAgua, embalse->getAnchoMundo(), ALTO_PANTALLA - yAgua);

    dibujarTrayectoria();
}

void VistaJuego::actualizarCiudad()
{
    NivelCiudad *ciudad = juego->getCiudad();
    Jimmy *jimmy = ciudad->getJimmy();

    // las luces son huecos en la oscuridad: la linterna y los transformadores arreglados
    QPainterPath luces;
    luces.setFillRule(Qt::WindingFill);
    float radio = ciudad->radioLuz();
    luces.addEllipse(QPointF(jimmy->getX() + jimmy->getAncho() / 2,
                             jimmy->getY() + jimmy->getAlto() / 2), radio, radio);

    const QVector<Transformador *> &transformadores = ciudad->getTransformadores();
    for (int i = 0; i < transformadores.size(); i++) {
        Transformador *transformador = transformadores[i];
        barrasCarga[i]->setRect(transformador->getX() - 4, transformador->getY() - 12,
                                ANCHO_BARRA * transformador->porcentaje(), 6);
        if (transformador->estaListo()) {
            barrasCarga[i]->setBrush(QColor(90, 220, 90));
            luces.addEllipse(QPointF(transformador->getX() + transformador->getAncho() / 2,
                                     transformador->getY() + transformador->getAlto() / 2),
                             LUZ_TRANSFORMADOR, LUZ_TRANSFORMADOR);
        }
    }

    // goddard tambien alumbra un poco
    Goddard *goddard = ciudad->getGoddard();
    luces.addEllipse(QPointF(goddard->getX() + goddard->getAncho() / 2,
                             goddard->getY() + goddard->getAlto() / 2),
                     goddard->radioLuz(), goddard->radioLuz());

    QPainterPath todo;
    todo.addRect(0, -MARGEN_MARCADOR, ciudad->getAnchoMundo(),
                 ciudad->getAltoMundo() + MARGEN_MARCADOR);
    oscuridad->setPath(todo.subtracted(luces));

    // los ladrones aturdidos se ven mas claritos
    const QVector<Entidad *> &entidades = ciudad->getEntidades();
    const QVector<Ladron *> &ladrones = ciudad->getLadrones();
    for (int i = 0; i < ladrones.size(); i++) {
        int indice = entidades.indexOf(ladrones[i]);
        if (ladrones[i]->estaAturdido()) {
            dibujos[indice]->setBrush(QColor(170, 210, 180));
        } else if (ladrones[i]->estaPersiguiendo()) {
            dibujos[indice]->setBrush(QColor(200, 120, 30));
        } else {
            dibujos[indice]->setBrush(colorDe("ladron"));
        }
        // cuando goddard lo descubre se pinta por encima de la oscuridad
        if (ladrones[i]->estaDescubierto()) {
            dibujos[indice]->setZValue(7);
        } else {
            dibujos[indice]->setZValue(0);
        }
    }

    // el borde de goddard muestra que accion escogio
    int indiceGoddard = entidades.indexOf(goddard);
    dibujos[indiceGoddard]->setPen(QPen(colorDeAccion(goddard->getAccion()), 3));
}

void VistaJuego::dibujarTrayectoria()
{
    Jimmy *jimmy = juego->getNivel()->getJimmy();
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

void VistaJuego::actualizarMarcador(float camaraX, float camaraY)
{
    Nivel *nivel = juego->getNivel();
    Jimmy *jimmy = nivel->getJimmy();
    int segundos = int(nivel->tiempoRestante());
    QString mensaje;

    if (juego->getEmbalse() != nullptr) {
        NivelEmbalse *embalse = juego->getEmbalse();
        marcador->mostrarEmbalse(segundos, jimmy->getVidas(), jimmy->getPiezas(),
                                 embalse->getPiezasEntregadas(), embalse->getPiezasTotales());
        if (nivel->getEstado() == GANADO) {
            mensaje = QString("El generador quedo armado\nPuntaje: %1\nEnter para ir a Medellin")
                          .arg(juego->getPuntaje());
        } else if (nivel->getEstado() == PERDIDO) {
            mensaje = "La central se apago\nR para intentarlo otra vez";
        }
    } else {
        NivelCiudad *ciudad = juego->getCiudad();
        marcador->mostrarCiudad(segundos, jimmy->getBateria(), ciudad->transformadoresListos(),
                                ciudad->getTransformadores().size(),
                                ciudad->getNombreDificultad());

        Goddard *goddard = ciudad->getGoddard();
        QString acciones[4] = {"SIGUE", "ALERTA", "ILUMINA", "DEFIENDE"};
        float pesos[4];
        for (int i = 0; i < 4; i++) {
            pesos[i] = goddard->getPeso(TipoAccion(i));
        }
        marcador->setGoddard(acciones[goddard->getAccion()],
                             colorDeAccion(goddard->getAccion()), pesos);
        if (nivel->getEstado() == GANADO) {
            mensaje = QString("Volvio la luz a Medellin\nPuntaje: %1\nEnter para jugar de nuevo")
                          .arg(juego->getPuntaje());
        } else if (nivel->getEstado() == PERDIDO) {
            mensaje = "Amanecio y la ciudad sigue a oscuras\n"
                      "R para intentarlo otra vez\n"
                      "Enter para cambiar la dificultad";
        } else if (ciudad->mostrarAvisoHora()) {
            mensaje = "Hora Gaviria\nEl gobierno adelanto el reloj";
        }
    }

    marcador->setGenio(jimmy->cargaGenio(), jimmy->enModoGenio(), jimmy->conDolorDeCabeza());
    marcador->setMensaje(mensaje);
    marcador->setPos(camaraX, camaraY);
}
