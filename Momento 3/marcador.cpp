#include "marcador.h"

#include <QPainter>
#include <QPainterPath>
#include <QStringList>

const float ANCHO_MARCADOR = 960;
const float ALTO_MARCADOR = 540;
const QColor AMARILLO(250, 205, 50);
const QColor GRIS_CLARO(170, 178, 195);
const QColor FONDO(16, 20, 34, 220);
const QColor VACIO(60, 66, 84);

Marcador::Marcador()
{
    esCiudad = false;
    segundos = 0;
    vidas = 0;
    cargando = 0;
    entregadas = 0;
    total = 0;
    bateria = 0;
    cargaGenio = 0;
    genioActivo = false;
    conDolor = false;
}

QRectF Marcador::boundingRect() const
{
    // ocupa toda la pantalla porque tambien pinta el mensaje del centro
    return QRectF(0, 0, ANCHO_MARCADOR, ALTO_MARCADOR);
}

void Marcador::paint(QPainter *pintor, const QStyleOptionGraphicsItem *opcion, QWidget *widget)
{
    (void)opcion;
    (void)widget;
    pintor->setRenderHint(QPainter::Antialiasing);

    // franja de arriba
    pintor->setPen(Qt::NoPen);
    pintor->setBrush(FONDO);
    pintor->drawRoundedRect(QRectF(10, 8, 940, 46), 12, 12);
    pintor->setBrush(AMARILLO);
    pintor->drawRoundedRect(QRectF(10, 8, 6, 46), 3, 3);

    pintarReloj(pintor);
    if (esCiudad) {
        pintarBateria(pintor, 170);
        pintarTransformadores(pintor, 390);
        pintarGenio(pintor, 560);
        pintarTitulo(pintor, 790, "MEDELLIN");
    } else {
        pintarVidas(pintor, 170);
        pintarPiezas(pintor, 310);
        pintarGenio(pintor, 500);
        pintarTitulo(pintor, 790, "EMBALSE");
    }

    // a la derecha va en que nivel esta
    QFont letra = pintor->font();
    letra.setBold(true);
    letra.setPointSize(11);
    pintor->setFont(letra);
    pintor->setPen(Qt::white);
    if (esCiudad) {
        pintor->drawText(QPointF(790, 44), dificultad.toUpper());
    } else {
        pintor->drawText(QPointF(790, 44), "GUATAPE 1992");
    }

    if (!mensaje.isEmpty()) {
        pintarMensaje(pintor);
    }
}

void Marcador::pintarTitulo(QPainter *pintor, float x, const QString &texto)
{
    QFont letra = pintor->font();
    letra.setBold(true);
    letra.setPointSize(7);
    letra.setLetterSpacing(QFont::AbsoluteSpacing, 1.5);
    pintor->setFont(letra);
    pintor->setPen(GRIS_CLARO);
    pintor->drawText(QPointF(x, 23), texto);
}

void Marcador::pintarReloj(QPainter *pintor)
{
    // relojito redondo con sus dos manecillas
    QColor color = Qt::white;
    if (segundos <= 30) {
        color = QColor(240, 80, 70);
    }
    pintor->setBrush(Qt::NoBrush);
    pintor->setPen(QPen(color, 2.5));
    pintor->drawEllipse(QPointF(44, 31), 12, 12);
    pintor->drawLine(QPointF(44, 31), QPointF(44, 23));
    pintor->drawLine(QPointF(44, 31), QPointF(50, 34));

    QFont letra = pintor->font();
    letra.setBold(true);
    letra.setPointSize(18);
    letra.setLetterSpacing(QFont::AbsoluteSpacing, 0);
    pintor->setFont(letra);
    QString texto = QString("%1:%2").arg(segundos / 60).arg(segundos % 60, 2, 10, QChar('0'));
    pintor->drawText(QPointF(66, 40), texto);
}

void Marcador::pintarVidas(QPainter *pintor, float x)
{
    pintarTitulo(pintor, x, "VIDAS");
    for (int i = 0; i < 3; i++) {
        // un corazon hecho con dos curvas
        float cx = x + 10 + i * 30;
        float cy = 30;
        QPainterPath corazon;
        corazon.moveTo(cx, cy + 14);
        corazon.cubicTo(cx - 20, cy, cx - 6, cy - 9, cx, cy);
        corazon.cubicTo(cx + 6, cy - 9, cx + 20, cy, cx, cy + 14);
        pintor->setPen(Qt::NoPen);
        if (i < vidas) {
            pintor->setBrush(QColor(230, 60, 70));
        } else {
            pintor->setBrush(VACIO);
        }
        pintor->drawPath(corazon);
    }
}

void Marcador::pintarPiezas(QPainter *pintor, float x)
{
    pintarTitulo(pintor, x, "GENERADOR");
    for (int i = 0; i < total; i++) {
        // verdes las entregadas, amarillas las que lleva encima y vacias las que faltan
        QRectF casilla(x + i * 26, 28, 20, 18);
        pintor->setPen(Qt::NoPen);
        if (i < entregadas) {
            pintor->setBrush(QColor(90, 205, 110));
        } else if (i < entregadas + cargando) {
            pintor->setBrush(AMARILLO);
        } else {
            pintor->setBrush(VACIO);
        }
        pintor->drawRoundedRect(casilla, 4, 4);
    }
}

void Marcador::pintarBateria(QPainter *pintor, float x)
{
    pintarTitulo(pintor, x, "BATERIA");

    // la pila con su puntica
    pintor->setPen(QPen(Qt::white, 2));
    pintor->setBrush(Qt::NoBrush);
    pintor->drawRoundedRect(QRectF(x, 28, 130, 18), 4, 4);
    pintor->setPen(Qt::NoPen);
    pintor->setBrush(Qt::white);
    pintor->drawRect(QRectF(x + 131, 33, 4, 8));

    QColor color(90, 205, 110);
    if (bateria < 25) {
        color = QColor(240, 80, 70);
    } else if (bateria < 55) {
        color = AMARILLO;
    }
    pintor->setBrush(color);
    pintor->drawRoundedRect(QRectF(x + 3, 31, 124 * bateria / 100, 12), 2, 2);

    QFont letra = pintor->font();
    letra.setBold(true);
    letra.setPointSize(11);
    letra.setLetterSpacing(QFont::AbsoluteSpacing, 0);
    pintor->setFont(letra);
    pintor->setPen(Qt::white);
    pintor->drawText(QPointF(x + 144, 43), QString("%1%").arg(int(bateria)));
}

void Marcador::pintarTransformadores(QPainter *pintor, float x)
{
    pintarTitulo(pintor, x, "TRANSFORMADORES");
    for (int i = 0; i < total; i++) {
        // un bombillo por transformador, prendido si ya esta arreglado
        QPointF centro(x + 10 + i * 30, 37);
        pintor->setPen(Qt::NoPen);
        if (i < entregadas) {
            pintor->setBrush(QColor(250, 205, 50, 70));
            pintor->drawEllipse(centro, 13, 13);
            pintor->setBrush(AMARILLO);
        } else {
            pintor->setBrush(VACIO);
        }
        pintor->drawEllipse(centro, 8, 8);
    }
}

void Marcador::pintarGenio(QPainter *pintor, float x)
{
    QString titulo = "GENIO  (G)";
    QColor color(80, 160, 240);
    if (genioActivo) {
        titulo = "GENIO ACTIVO";
        color = QColor(120, 220, 250);
    } else if (conDolor) {
        titulo = "DOLOR DE CABEZA";
        color = QColor(170, 100, 190);
    } else if (cargaGenio < 1) {
        titulo = "GENIO  CARGANDO";
    }
    pintarTitulo(pintor, x, titulo);

    pintor->setPen(Qt::NoPen);
    pintor->setBrush(VACIO);
    pintor->drawRoundedRect(QRectF(x, 31, 180, 12), 6, 6);
    pintor->setBrush(color);
    float lleno = 180 * cargaGenio;
    if (conDolor) {
        lleno = 180;
    }
    if (lleno > 0) {
        pintor->drawRoundedRect(QRectF(x, 31, lleno, 12), 6, 6);
    }
}

void Marcador::pintarMensaje(QPainter *pintor)
{
    // cartel del centro: la primera linea va grande y las demas pequeñas
    QStringList lineas = mensaje.split('\n');
    float alto = 60 + lineas.size() * 30;
    QRectF caja(180, 200, 600, alto);

    pintor->setPen(QPen(AMARILLO, 2));
    pintor->setBrush(FONDO);
    pintor->drawRoundedRect(caja, 14, 14);

    QFont letra = pintor->font();
    letra.setBold(true);
    letra.setLetterSpacing(QFont::AbsoluteSpacing, 0);
    for (int i = 0; i < lineas.size(); i++) {
        if (i == 0) {
            letra.setPointSize(20);
            pintor->setPen(AMARILLO);
        } else {
            letra.setPointSize(12);
            pintor->setPen(Qt::white);
        }
        pintor->setFont(letra);
        QRectF renglon(caja.left(), caja.top() + 22 + i * 34, caja.width(), 34);
        pintor->drawText(renglon, Qt::AlignCenter, lineas[i]);
    }
}

void Marcador::mostrarEmbalse(int segundos, int vidas, int cargando, int entregadas, int total)
{
    esCiudad = false;
    this->segundos = segundos;
    this->vidas = vidas;
    this->cargando = cargando;
    this->entregadas = entregadas;
    this->total = total;
    update();
}

void Marcador::mostrarCiudad(int segundos, float bateria, int listos, int total,
                             const QString &dificultad)
{
    esCiudad = true;
    this->segundos = segundos;
    this->bateria = bateria;
    // en la ciudad "entregadas" son los transformadores que ya prendieron
    this->entregadas = listos;
    this->total = total;
    this->dificultad = dificultad;
    update();
}

void Marcador::setGenio(float carga, bool activo, bool conDolor)
{
    cargaGenio = carga;
    genioActivo = activo;
    this->conDolor = conDolor;
}

void Marcador::setMensaje(const QString &texto)
{
    mensaje = texto;
}
