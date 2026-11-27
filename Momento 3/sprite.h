#ifndef SPRITE_H
#define SPRITE_H

#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QString>

// dibujo animado de una entidad. la hoja tiene una animacion por fila
class Sprite : public QGraphicsPixmapItem
{
public:
    // lanza una excepcion si la imagen no esta en los recursos
    Sprite(const QString &nombre, int anchoCuadro, int altoCuadro);

    void setAnimacion(int fila, int cuadros);
    void setCuadro(int fila, int cuadro);
    void animar(float dt);
    void voltear(bool haciaIzquierda);

    int getAnchoCuadro() const;
    int getAltoCuadro() const;

private:
    void recortar();

    QPixmap hoja;
    int anchoCuadro;
    int altoCuadro;
    int fila;
    int cuadros;
    int cuadro;
    float tiempo;
    bool volteado;
};

#endif // SPRITE_H
