#include "sprite.h"

#include <QTransform>
#include <stdexcept>

// cada cuanto cambia de cuadro
const float TIEMPO_CUADRO = 0.12f;

Sprite::Sprite(const QString &nombre, int anchoCuadro, int altoCuadro)
{
    if (!hoja.load(":/sprites/" + nombre + ".png")) {
        throw std::runtime_error("no se encontro la imagen " + nombre.toStdString() + ".png");
    }
    this->anchoCuadro = anchoCuadro;
    this->altoCuadro = altoCuadro;
    fila = 0;
    cuadros = 1;
    cuadro = 0;
    tiempo = 0;
    volteado = false;
    recortar();
}

void Sprite::setAnimacion(int fila, int cuadros)
{
    // si ya esta en esa animacion no la reinicia
    if (this->fila == fila && this->cuadros == cuadros) {
        return;
    }
    this->fila = fila;
    this->cuadros = cuadros;
    cuadro = 0;
    tiempo = 0;
    recortar();
}

void Sprite::setCuadro(int fila, int cuadro)
{
    if (this->fila == fila && this->cuadro == cuadro && cuadros == 1) {
        return;
    }
    this->fila = fila;
    this->cuadro = cuadro;
    cuadros = 1;
    recortar();
}

void Sprite::animar(float dt)
{
    if (cuadros <= 1) {
        return;
    }
    tiempo += dt;
    if (tiempo >= TIEMPO_CUADRO) {
        tiempo = 0;
        cuadro = (cuadro + 1) % cuadros;
        recortar();
    }
}

void Sprite::voltear(bool haciaIzquierda)
{
    if (volteado != haciaIzquierda) {
        volteado = haciaIzquierda;
        recortar();
    }
}

void Sprite::recortar()
{
    // saca de la hoja el pedazo que toca
    QPixmap pedazo = hoja.copy(cuadro * anchoCuadro, fila * altoCuadro, anchoCuadro, altoCuadro);
    if (volteado) {
        pedazo = pedazo.transformed(QTransform().scale(-1, 1));
    }
    setPixmap(pedazo);
}

int Sprite::getAnchoCuadro() const
{
    return anchoCuadro;
}

int Sprite::getAltoCuadro() const
{
    return altoCuadro;
}
