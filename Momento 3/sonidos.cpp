#include "sonidos.h"

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QUrl>

const float VOLUMEN_MUSICA = 0.3f;

Sonidos::Sonidos(QObject *parent)
    : QObject(parent)
{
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
}

void Sonidos::cargarEfecto(const QString &nombre, float volumen)
{
    QSoundEffect *efecto = new QSoundEffect(this);
    efecto->setSource(QUrl("qrc:/sonidos/" + nombre + ".wav"));
    efecto->setVolume(volumen);
    efectos[nombre] = efecto;
}

void Sonidos::ponerMusica(const QString &nombre)
{
    // si ya esta sonando esa no se reinicia
    if (nombre == musicaActual) {
        return;
    }
    musicaActual = nombre;
    musica->setSource(QUrl("qrc:/sonidos/" + nombre + ".mp3"));
    musica->play();
}

void Sonidos::pararMusica()
{
    musica->stop();
    musicaActual = "";
}

void Sonidos::tocar(const QString &nombre)
{
    // si ese mismo sonido todavia esta sonando no se vuelve a empezar
    if (efectos.contains(nombre) && !efectos[nombre]->isPlaying()) {
        efectos[nombre]->play();
    }
}
