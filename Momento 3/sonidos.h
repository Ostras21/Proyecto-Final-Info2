#ifndef SONIDOS_H
#define SONIDOS_H

#include <QObject>
#include <QMap>
#include <QString>

class QMediaPlayer;
class QAudioOutput;
class QSoundEffect;

// se encarga de la musica de fondo y de los sonidos cortos del juego
class Sonidos : public QObject
{
public:
    explicit Sonidos(QObject *parent = nullptr);

    void ponerMusica(const QString &nombre);
    void pararMusica();
    void tocar(const QString &nombre);

private:
    void cargarEfecto(const QString &nombre, float volumen);

    QMediaPlayer *musica;
    QAudioOutput *salida;
    // cada efecto se busca por su nombre
    QMap<QString, QSoundEffect *> efectos;
    QString musicaActual;
};

#endif // SONIDOS_H
