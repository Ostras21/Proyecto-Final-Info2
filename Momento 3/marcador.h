#ifndef MARCADOR_H
#define MARCADOR_H

#include <QGraphicsItem>
#include <QString>
#include <QColor>

// tablero que va pegado arriba de la pantalla con el tiempo, las vidas y lo demas
class Marcador : public QGraphicsItem
{
public:
    Marcador();

    QRectF boundingRect() const override;
    void paint(QPainter *pintor, const QStyleOptionGraphicsItem *opcion, QWidget *widget) override;

    void mostrarEmbalse(int segundos, int vidas, int cargando, int entregadas, int total);
    void mostrarCiudad(int segundos, float bateria, int listos, int total,
                       const QString &dificultad);
    void setGenio(float carga, bool activo, bool conDolor);
    void setMensaje(const QString &texto);
    // la accion que escogio goddard y que tanto confia en cada una
    void setGoddard(const QString &accion, const QColor &color, const float pesos[4]);

private:
    void pintarReloj(QPainter *pintor);
    void pintarVidas(QPainter *pintor, float x);
    void pintarPiezas(QPainter *pintor, float x);
    void pintarBateria(QPainter *pintor, float x);
    void pintarTransformadores(QPainter *pintor, float x);
    void pintarGenio(QPainter *pintor, float x, float ancho);
    void pintarGoddard(QPainter *pintor, float x);
    void pintarMensaje(QPainter *pintor);
    void pintarTitulo(QPainter *pintor, float x, const QString &texto);

    bool esCiudad;
    int segundos;
    int vidas;
    int cargando;
    int entregadas;
    int total;
    float bateria;
    QString dificultad;
    float cargaGenio;
    bool genioActivo;
    bool conDolor;
    QString mensaje;
    QString accionGoddard;
    QColor colorGoddard;
    float pesosGoddard[4];
};

#endif // MARCADOR_H
