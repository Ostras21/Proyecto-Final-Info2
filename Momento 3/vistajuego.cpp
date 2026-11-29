#include "vistajuego.h"
#include "juego.h"
#include "marcador.h"
#include "sprite.h"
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
#include <QGraphicsPixmapItem>
#include <QGraphicsPathItem>
#include <QGraphicsTextItem>
#include <QPainterPath>
#include <QPolygonF>
#include <QLinearGradient>
#include <QRandomGenerator>
#include <QKeyEvent>
#include <QMessageBox>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QUrl>
#include <cmath>
#include <stdexcept>

const int ANCHO_PANTALLA = 960;
const int ALTO_PANTALLA = 540;
const float BAJON_ROBO = 10;
const float VOLUMEN_MUSICA = 0.3f;
// que tanto avanza cada capa del fondo cuando la camara avanza 1
const float AVANCE_CIELO = 0.12f;
const float AVANCE_PIEDRA = 0.3f;
const float AVANCE_ORILLA = 0.5f;
const float X_PIEDRA = 1150;
const float Y_PIEDRA = 92;
const float Y_ORILLA_FONDO = 218;
// el reloj suena cada 16 ms, mas o menos 60 veces por segundo
const int MS_POR_CUADRO = 16;
const int PUNTOS_TRAYECTORIA = 14;
const float ANCHO_BARRA = 44;
// lo que alumbra un transformador ya arreglado
const float LUZ_TRANSFORMADOR = 170;
// en la ciudad la camara puede subir un poco mas para que el marcador no tape la calle de arriba
const float MARGEN_MARCADOR = 60;
// cuanto baja el dibujo de jimmy cuando cuelga, para que las manos queden en el gancho
const float BAJAR_COLGADO = 28;
// altura del centro del cuerpo de goddard dentro de su cuadro
const float CENTRO_GODDARD = 31;
// punto del dibujo del gancho donde se agarra jimmy, y cuanto hay de ahi a la argolla
const float CURVA_GANCHO_X = 13;
const float CURVA_GANCHO_Y = 36;
const float LARGO_GANCHO = 34;
// donde queda la puerta dentro del dibujo de la casa, y la altura de la orilla
const float PUERTA_CASA = 122;
const float Y_ORILLA_FINAL = 380;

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

    musica = new QMediaPlayer(this);
    salida = new QAudioOutput(this);
    salida->setVolume(VOLUMEN_MUSICA);
    musica->setAudioOutput(salida);
    musica->setLoops(QMediaPlayer::Infinite);
    cargarEfecto("salto", 0.35f);
    cargarEfecto("pieza", 0.7f);
    cargarEfecto("golpe", 0.8f);
    cargarEfecto("encendido", 1.0f);
    cargarEfecto("alerta", 0.6f);
    cargarEfecto("ganar", 0.7f);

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

        // se borran los dibujos del nivel anterior y se hacen los del nuevo
        limpiarEscena();
        Nivel *nivel = juego->getNivel();
        escena->setSceneRect(0, 0, nivel->getAnchoMundo(), nivel->getAltoMundo());
        controles = Controles();
        mirandoIzquierda = false;
        crearDibujos();

        if (numero == 1) {
            ponerMusica("musica_embalse");
        } else {
            ponerMusica("musica_ciudad");
        }
        recordarEstado();
    } catch (const std::exception &error) {
        // puede fallar el nivel o que falte una imagen: se avisa en vez de cerrarse
        QMessageBox::critical(this, "No se pudo cargar el nivel", error.what());
    }
}

void VistaJuego::limpiarEscena()
{
    escena->clear();
    dibujos.clear();
    sprites.clear();
    desfases.clear();
    posAnterior.clear();
    cables.clear();
    puntosSalto.clear();
    barrasCarga.clear();
    ventanas.clear();
    textoEmpezar = nullptr;
    dibujoAgua = nullptr;
    capaCielo = nullptr;
    capaPiedra = nullptr;
    capaOrilla = nullptr;
    fondoAgua = nullptr;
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

    Nivel *nivel = juego->getNivel();
    bool esCiudad = juego->getCiudad() != nullptr;
    const QVector<Entidad *> &entidades = nivel->getEntidades();
    for (int i = 0; i < entidades.size(); i++) {
        Entidad *entidad = entidades[i];
        posAnterior.append(QPointF(entidad->getX(), entidad->getY()));

        if (entidad->getNombre() == "plataforma") {
            // las plataformas cambian de tamaño, por eso van con mosaico y no con sprite
            // el borde oscuro es para que no se confundan con el fondo
            QGraphicsRectItem *tierra = escena->addRect(0, 0, entidad->getAncho(), entidad->getAlto(),
                                                        QPen(QColor(46, 30, 20), 2),
                                                        QBrush(QPixmap(":/sprites/tierra.png")));
            QGraphicsRectItem *pasto = new QGraphicsRectItem(0, 0, entidad->getAncho(), 10, tierra);
            pasto->setPen(Qt::NoPen);
            pasto->setBrush(QBrush(QPixmap(":/sprites/pasto.png")));
            dibujos.append(tierra);
            sprites.append(nullptr);
            desfases.append(QPointF(0, 0));
            continue;
        }

        Sprite *sprite = crearSprite(entidad, esCiudad);
        escena->addItem(sprite);
        dibujos.append(sprite);
        sprites.append(sprite);

        // donde queda el dibujo con respecto a la caja de la entidad: casi todos van centrados
        float dx = entidad->getAncho() / 2 - sprite->getAnchoCuadro() / 2.0f;
        float dy = entidad->getAlto() / 2 - sprite->getAltoCuadro() / 2.0f;
        if (!esCiudad && entidad->getNombre() == "jimmy") {
            // jimmy va parado sobre el borde de abajo de su caja
            dy = entidad->getAlto() - sprite->getAltoCuadro();
        } else if (entidad->getNombre() == "balsa") {
            // la balsa se alinea por arriba, que es donde se para jimmy
            dy = 0;
        } else if (entidad->getNombre() == "gancho") {
            // la caja del gancho es la curva de abajo; la argolla queda por encima
            dx = entidad->getAncho() / 2 - CURVA_GANCHO_X;
            dy = entidad->getAlto() / 2 - CURVA_GANCHO_Y;
            sprite->setTransformOriginPoint(CURVA_GANCHO_X, CURVA_GANCHO_Y);
            sprite->setTransformationMode(Qt::SmoothTransformation);
        }
        if (esCiudad) {
            // vistos desde arriba giran sobre su centro
            QPointF centro(sprite->getAnchoCuadro() / 2.0, sprite->getAltoCuadro() / 2.0);
            if (entidad->getNombre() == "goddard") {
                // el cuerpo de goddard queda en la parte de abajo del cuadro
                dy = entidad->getAlto() / 2 - CENTRO_GODDARD;
                centro.setY(CENTRO_GODDARD);
            }
            sprite->setTransformOriginPoint(centro);
            sprite->setTransformationMode(Qt::SmoothTransformation);
        }
        desfases.append(QPointF(dx, dy));

        if (entidad == nivel->getJimmy()) {
            spriteJimmy = sprite;
            sprite->setZValue(3);
        }
    }

    // el marcador va por encima de todo y se mueve con la camara
    marcador = new Marcador();
    marcador->setZValue(10);
    escena->addItem(marcador);

    actualizarDibujos();
}

Sprite *VistaJuego::crearSprite(Entidad *entidad, bool esCiudad)
{
    QString nombre = entidad->getNombre();
    if (nombre == "jimmy" && esCiudad) {
        return new Sprite("patineta", 44, 70);
    }
    if (nombre == "jimmy") {
        return new Sprite("jimmy", 56, 88);
    }
    if (nombre == "goddard") {
        return new Sprite("goddard", 32, 50);
    }
    if (nombre == "ladron") {
        return new Sprite("ladron", 52, 52);
    }
    if (nombre == "gallinazo") {
        Sprite *sprite = new Sprite("gallinazo", 72, 53);
        sprite->setAnimacion(0, 2);
        return sprite;
    }
    if (nombre == "balsa") {
        return new Sprite("balsa", 118, 14);
    }
    if (nombre == "gancho") {
        return new Sprite("gancho", 26, 46);
    }
    if (nombre == "transformador") {
        return new Sprite("transformador", 56, 33);
    }
    // lo que queda son las piezas del generador, cada una con una imagen de su mismo nombre
    return new Sprite(nombre, 28, 28);
}

void VistaJuego::crearDibujosEmbalse()
{
    NivelEmbalse *embalse = juego->getEmbalse();
    float ancho = embalse->getAnchoMundo();

    escena->setBackgroundBrush(QColor(74, 168, 250));

    // el fondo son tres capas que se mueven mas lento que la camara
    // cielo y orilla son imagenes que se repiten, por eso van como textura
    capaCielo = escena->addRect(0, 0, ancho, ALTO_PANTALLA, QPen(Qt::NoPen),
                                QBrush(QPixmap(":/sprites/cielo.png")));
    capaCielo->setZValue(-9);

    capaPiedra = escena->addPixmap(QPixmap(":/sprites/piedra.png"));
    capaPiedra->setZValue(-8);

    QPixmap imagenOrilla(":/sprites/orilla.png");
    capaOrilla = escena->addRect(0, 0, ancho, imagenOrilla.height(), QPen(Qt::NoPen),
                                 QBrush(imagenOrilla));
    capaOrilla->setZValue(-7);

    // casa de maquinas, donde se entregan las piezas
    // la puerta queda en la mitad de la zona de entrega y la base sobre la orilla
    QPixmap imagenCasa(":/sprites/casa.png");
    QGraphicsPixmapItem *casa = escena->addPixmap(imagenCasa);
    casa->setPos(embalse->getXCasa() + embalse->getAnchoCasa() / 2 - PUERTA_CASA,
                 Y_ORILLA_FINAL - imagenCasa.height());
    casa->setZValue(-1);

    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        // la grua de donde cuelga el cable
        Vector2D pivote = ganchos[i]->getPivote();
        escena->addRect(pivote.x - 90, pivote.y - 12, 180, 10, QPen(QColor(50, 50, 56)),
                        QBrush(QColor(214, 170, 50)))->setZValue(-2);
        cables.append(escena->addLine(0, 0, 0, 0, QPen(QColor(50, 50, 56), 3)));
    }

    for (int i = 0; i < PUNTOS_TRAYECTORIA; i++) {
        QGraphicsEllipseItem *punto = escena->addEllipse(-3, -3, 6, 6, QPen(Qt::NoPen),
                                                         QBrush(Qt::white));
        punto->setZValue(8);
        puntosSalto.append(punto);
    }

    // el agua son dos capas: una de fondo y otra medio transparente por delante
    fondoAgua = escena->addRect(0, 0, ancho, ALTO_PANTALLA, QPen(Qt::NoPen),
                                QBrush(QColor(46, 104, 170)));
    fondoAgua->setZValue(-3);
    dibujoAgua = escena->addRect(0, 0, ancho, ALTO_PANTALLA, QPen(QColor(200, 230, 250), 2),
                                 QBrush(QColor(40, 110, 190, 150)));
    dibujoAgua->setZValue(5);
}

void VistaJuego::crearDibujosCiudad()
{
    NivelCiudad *ciudad = juego->getCiudad();
    // el fondo son las calles
    escena->setBackgroundBrush(QBrush(QPixmap(":/sprites/asfalto.png")));

    // cada manzana tiene su anden y un techo distinto
    QString techos[3] = {":/sprites/techo1.png", ":/sprites/techo2.png", ":/sprites/techo3.png"};
    const QVector<QRectF> &edificios = ciudad->getEdificios();
    for (int i = 0; i < edificios.size(); i++) {
        escena->addRect(edificios[i].adjusted(-7, -7, 7, 7), QPen(Qt::NoPen),
                        QBrush(QColor(150, 150, 146)))->setZValue(-2);
        escena->addRect(edificios[i], QPen(QColor(40, 36, 36), 2),
                        QBrush(QPixmap(techos[i % 3])))->setZValue(-1);
    }

    // una barra encima de cada transformador para ver como va la carga
    const QVector<Transformador *> &transformadores = ciudad->getTransformadores();
    for (int i = 0; i < transformadores.size(); i++) {
        float x = transformadores[i]->getX() - 4;
        float y = transformadores[i]->getY() - 12;
        escena->addRect(x, y, ANCHO_BARRA, 6, QPen(Qt::black), QBrush(QColor(40, 40, 40)))
            ->setZValue(4);
        QGraphicsRectItem *barra = escena->addRect(x, y, 0, 6, QPen(Qt::NoPen),
                                                   QBrush(QColor(250, 210, 40)));
        barra->setZValue(4);
        barrasCarga.append(barra);
    }

    // todo lo que no este alumbrado queda tapado
    oscuridad = escena->addPath(QPainterPath(), QPen(Qt::NoPen), QBrush(QColor(0, 0, 10, 240)));
    oscuridad->setZValue(6);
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
        // atajo para pasar a la ciudad sin terminar el embalse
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

    // el salto suena si oprimio la tecla y de verdad podia saltar
    Jimmy *jimmy = juego->getNivel()->getJimmy();
    bool puedeSaltar = jimmy->estaEnSuelo() || jimmy->estaColgado();
    if (controles.saltar && puedeSaltar && juego->getEmbalse() != nullptr
        && juego->getNivel()->getEstado() == JUGANDO) {
        tocar("salto");
    }

    juego->actualizar(dt, controles);
    revisarSonidos();
    // saltar y genio solo cuentan una vez por cada vez que se oprimen
    controles.saltar = false;
    controles.genio = false;

    actualizarDibujos();
}

void VistaJuego::actualizarDibujos()
{
    float dt = MS_POR_CUADRO / 1000.0f;
    Nivel *nivel = juego->getNivel();
    bool esCiudad = juego->getCiudad() != nullptr;
    const QVector<Entidad *> &entidades = nivel->getEntidades();

    for (int i = 0; i < entidades.size(); i++) {
        Entidad *entidad = entidades[i];
        dibujos[i]->setPos(entidad->getX() + desfases[i].x(), entidad->getY() + desfases[i].y());
        dibujos[i]->setVisible(entidad->estaActiva());

        if (sprites[i] == nullptr) {
            continue;
        }
        sprites[i]->animar(dt);

        // hacia donde se movio desde el cuadro pasado
        float movX = entidad->getX() - posAnterior[i].x();
        float movY = entidad->getY() - posAnterior[i].y();
        posAnterior[i] = QPointF(entidad->getX(), entidad->getY());
        bool seMovio = std::fabs(movX) + std::fabs(movY) > 0.3f;

        if (esCiudad && seMovio && entidad->getNombre() != "transformador") {
            // en la ciudad los dibujos giran hacia donde van
            float angulo = std::atan2(movY, movX) * 180 / 3.14159265f;
            if (entidad->getNombre() == "ladron") {
                // el ladron esta dibujado mirando hacia abajo y los otros hacia arriba
                sprites[i]->setRotation(angulo - 90);
            } else {
                sprites[i]->setRotation(angulo + 90);
            }
        }
        if (!esCiudad && entidad->getNombre() == "gallinazo" && seMovio) {
            sprites[i]->voltear(movX < 0);
        }
    }

    if (juego->getEmbalse() != nullptr) {
        actualizarEmbalse();
    } else {
        actualizarCiudad();
    }

    // recien golpeado se ve medio transparente
    Jimmy *jimmy = nivel->getJimmy();
    if (jimmy->esInmune()) {
        spriteJimmy->setOpacity(0.5);
    } else {
        spriteJimmy->setOpacity(1);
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
    if (esCiudad) {
        topeArriba = -MARGEN_MARCADOR;
    }
    if (camaraY < topeArriba) {
        camaraY = topeArriba;
    }
    if (camaraY > nivel->getAltoMundo() - ALTO_PANTALLA) {
        camaraY = nivel->getAltoMundo() - ALTO_PANTALLA;
    }
    setSceneRect(camaraX, camaraY, ANCHO_PANTALLA, ALTO_PANTALLA);

    if (!esCiudad) {
        moverFondo(camaraX);
    }

    actualizarMarcador(camaraX, camaraY);
}

void VistaJuego::cargarEfecto(const QString &nombre, float volumen)
{
    QSoundEffect *efecto = new QSoundEffect(this);
    efecto->setSource(QUrl("qrc:/sonidos/" + nombre + ".wav"));
    efecto->setVolume(volumen);
    efectos[nombre] = efecto;
}

void VistaJuego::ponerMusica(const QString &nombre)
{
    // si ya esta sonando esa no se reinicia
    if (nombre == musicaActual) {
        return;
    }
    musicaActual = nombre;
    musica->setSource(QUrl("qrc:/sonidos/" + nombre + ".mp3"));
    musica->play();
}

void VistaJuego::pararMusica()
{
    musica->stop();
    musicaActual = "";
}

void VistaJuego::tocar(const QString &nombre)
{
    // si ese mismo sonido todavia esta sonando no se vuelve a empezar
    if (efectos.contains(nombre) && !efectos[nombre]->isPlaying()) {
        efectos[nombre]->play();
    }
}

void VistaJuego::recordarEstado()
{
    Nivel *nivel = juego->getNivel();
    Jimmy *jimmy = nivel->getJimmy();
    vidasAntes = jimmy->getVidas();
    piezasAntes = jimmy->getPiezas();
    bateriaAntes = jimmy->getBateria();
    estadoAntes = nivel->getEstado();
    encendidosAntes = 0;
    accionAntes = -1;

    NivelCiudad *ciudad = juego->getCiudad();
    if (ciudad != nullptr) {
        const QVector<Transformador *> &transformadores = ciudad->getTransformadores();
        for (int i = 0; i < transformadores.size(); i++) {
            if (transformadores[i]->estaListo()) {
                encendidosAntes++;
            }
        }
        accionAntes = int(ciudad->getGoddard()->getAccion());
    }
}

void VistaJuego::revisarSonidos()
{
    // la logica no sabe de sonidos: aca se compara con el cuadro anterior
    int vidas = vidasAntes;
    int piezas = piezasAntes;
    float bateria = bateriaAntes;
    int encendidos = encendidosAntes;
    int accion = accionAntes;
    EstadoNivel estado = estadoAntes;
    recordarEstado();

    Jimmy *jimmy = juego->getNivel()->getJimmy();
    if (jimmy->getVidas() < vidas) {
        tocar("golpe");
    }
    if (jimmy->getPiezas() > piezas) {
        tocar("pieza");
    }
    if (juego->getCiudad() != nullptr) {
        // la bateria baja de a poquitos, si baja de golpe es que lo robaron
        if (bateria - jimmy->getBateria() > BAJON_ROBO) {
            tocar("golpe");
        }
        if (encendidosAntes > encendidos) {
            tocar("encendido");
        }
        if (accionAntes != accion && accionAntes == int(ALERTAR)) {
            tocar("alerta");
        }
    }

    if (estadoAntes != estado && estadoAntes != JUGANDO) {
        pararMusica();
        if (estadoAntes == GANADO) {
            tocar("ganar");
        } else {
            tocar("golpe");
        }
    }
}

void VistaJuego::moverFondo(float camaraX)
{
    // entre mas lejos esta la capa, mas se va con la camara y menos parece moverse
    capaCielo->setPos(camaraX * (1 - AVANCE_CIELO), 0);
    capaPiedra->setPos(X_PIEDRA + camaraX * (1 - AVANCE_PIEDRA), Y_PIEDRA);
    capaOrilla->setPos(camaraX * (1 - AVANCE_ORILLA), Y_ORILLA_FONDO);
}

void VistaJuego::actualizarEmbalse()
{
    NivelEmbalse *embalse = juego->getEmbalse();
    Jimmy *jimmy = embalse->getJimmy();

    const QVector<Entidad *> &entidades = embalse->getEntidades();
    const QVector<Gancho *> &ganchos = embalse->getGanchos();
    for (int i = 0; i < ganchos.size(); i++) {
        Vector2D pivote = ganchos[i]->getPivote();
        Vector2D punta = ganchos[i]->getPunta();
        // angulo del cable con la vertical, el gancho cuelga inclinado igual que el
        float angulo = std::atan2(punta.x - pivote.x, punta.y - pivote.y);
        sprites[entidades.indexOf(ganchos[i])]->setRotation(-angulo * 180 / 3.14159265f);
        // el cable llega hasta la argolla, no hasta la curva
        cables[i]->setLine(pivote.x, pivote.y, punta.x - LARGO_GANCHO * std::sin(angulo),
                           punta.y - LARGO_GANCHO * std::cos(angulo));
    }

    // las piezas suben y bajan un poquito para que se noten, es solo del dibujo
    const QVector<Entidad *> &piezas = embalse->getPiezas();
    for (int i = 0; i < piezas.size(); i++) {
        QGraphicsItem *dibujo = dibujos[entidades.indexOf(piezas[i])];
        dibujo->setY(dibujo->y() + 4 * std::sin(3 * embalse->tiempoRestante() + i));
    }

    float yAgua = embalse->getYAgua();
    dibujoAgua->setRect(-5, yAgua, embalse->getAnchoMundo() + 10, ALTO_PANTALLA - yAgua + 5);
    fondoAgua->setRect(0, yAgua, embalse->getAnchoMundo(), ALTO_PANTALLA - yAgua);

    // se escoge la animacion de jimmy segun lo que este haciendo
    float vx = jimmy->getVelocidad().x;
    if (vx < -5) {
        mirandoIzquierda = true;
    } else if (vx > 5) {
        mirandoIzquierda = false;
    }
    spriteJimmy->voltear(mirandoIzquierda);

    if (jimmy->estaColgado()) {
        spriteJimmy->setAnimacion(3, 2);
        // colgado, las manos tienen que quedar en el gancho
        spriteJimmy->setY(spriteJimmy->y() + BAJAR_COLGADO);
    } else if (!jimmy->estaEnSuelo()) {
        spriteJimmy->setCuadro(2, 1);
    } else if (jimmy->conDolorDeCabeza()) {
        spriteJimmy->setAnimacion(6, 2);
    } else if (std::fabs(vx) > 5 && jimmy->getPiezas() > 0) {
        spriteJimmy->setAnimacion(4, 4);
    } else if (std::fabs(vx) > 5) {
        spriteJimmy->setAnimacion(1, 4);
    } else if (jimmy->enModoGenio()) {
        spriteJimmy->setAnimacion(5, 3);
    } else {
        spriteJimmy->setAnimacion(0, 2);
    }

    dibujarTrayectoria();
}

void VistaJuego::actualizarCiudad()
{
    NivelCiudad *ciudad = juego->getCiudad();
    Jimmy *jimmy = ciudad->getJimmy();
    const QVector<Entidad *> &entidades = ciudad->getEntidades();

    // jimmy en la patineta
    Vector2D velocidad = jimmy->getVelocidad();
    float rapidez = std::sqrt(velocidad.x * velocidad.x + velocidad.y * velocidad.y);
    if (jimmy->esInmune()) {
        spriteJimmy->setAnimacion(2, 2);
    } else if (rapidez > 25) {
        spriteJimmy->setAnimacion(1, 2);
    } else {
        spriteJimmy->setCuadro(0, 0);
    }

    // las luces son huecos en la oscuridad: la linterna, goddard y los transformadores arreglados
    QPainterPath luces;
    luces.setFillRule(Qt::WindingFill);
    float radio = ciudad->radioLuz();
    luces.addEllipse(QPointF(jimmy->getX() + jimmy->getAncho() / 2,
                             jimmy->getY() + jimmy->getAlto() / 2), radio, radio);

    const QVector<Transformador *> &transformadores = ciudad->getTransformadores();
    for (int i = 0; i < transformadores.size(); i++) {
        Transformador *transformador = transformadores[i];
        Sprite *sprite = sprites[entidades.indexOf(transformador)];
        barrasCarga[i]->setRect(transformador->getX() - 4, transformador->getY() - 12,
                                ANCHO_BARRA * transformador->porcentaje(), 6);
        if (transformador->estaListo()) {
            sprite->setCuadro(0, 1);
            barrasCarga[i]->setBrush(QColor(90, 220, 90));
            luces.addEllipse(QPointF(transformador->getX() + transformador->getAncho() / 2,
                                     transformador->getY() + transformador->getAlto() / 2),
                             LUZ_TRANSFORMADOR, LUZ_TRANSFORMADOR);
        }
    }

    Goddard *goddard = ciudad->getGoddard();
    luces.addEllipse(QPointF(goddard->getX() + goddard->getAncho() / 2,
                             goddard->getY() + goddard->getAlto() / 2),
                     goddard->radioLuz(), goddard->radioLuz());

    QPainterPath todo;
    todo.addRect(0, -MARGEN_MARCADOR, ciudad->getAnchoMundo(),
                 ciudad->getAltoMundo() + MARGEN_MARCADOR);
    oscuridad->setPath(todo.subtracted(luces));

    // goddard tiene un dibujo distinto para cada accion
    Sprite *spriteGoddard = sprites[entidades.indexOf(goddard)];
    if (goddard->getAccion() == ALERTAR) {
        spriteGoddard->setAnimacion(1, 2);
    } else if (goddard->getAccion() == ILUMINAR) {
        spriteGoddard->setCuadro(2, 0);
    } else if (goddard->getAccion() == INTERPONERSE) {
        spriteGoddard->setAnimacion(3, 2);
    } else {
        spriteGoddard->setAnimacion(0, 2);
    }

    const QVector<Ladron *> &ladrones = ciudad->getLadrones();
    for (int i = 0; i < ladrones.size(); i++) {
        Sprite *sprite = sprites[entidades.indexOf(ladrones[i])];
        if (ladrones[i]->estaAturdido()) {
            sprite->setAnimacion(2, 2);
        } else if (ladrones[i]->estaPersiguiendo()) {
            sprite->setAnimacion(1, 2);
        } else {
            sprite->setAnimacion(0, 2);
        }
        // cuando goddard lo descubre se pinta por encima de la oscuridad
        if (ladrones[i]->estaDescubierto()) {
            sprite->setZValue(7);
        } else {
            sprite->setZValue(0);
        }
    }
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
