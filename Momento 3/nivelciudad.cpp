#include "nivelciudad.h"
#include "jimmy.h"
#include "transformador.h"
#include "ladron.h"
#include "goddard.h"

#include <QCoreApplication>
#include <QRandomGenerator>
#include <stdexcept>
#include <cmath>

const float ANCHO_CIUDAD = 1920;
const float ALTO_CIUDAD = 1080;
const float TIEMPO_CIUDAD = 200;
const float ANCHO_CALLE = 100;
const float ANCHO_MANZANA = 355;
const float ALTO_MANZANA = 226;
const int COLUMNAS_MANZANAS = 4;
const int FILAS_MANZANAS = 3;

const float DISTANCIA_CARGA = 75;
const float DISTANCIA_SABOTAJE = 50;
const float BLOQUEO_SABOTAJE = 2;
const float BATERIA_ROBADA = 20;
const float BATERIA_PREMIO = 30;
const float TIEMPO_INMUNE = 1.5f;
const float ATURDIDO_GENIO = 4;
// cuanto se adelanta el reloj con la hora gaviria
const float ADELANTO_HORA = 40;
const float DURACION_AVISO = 4;

NivelCiudad::NivelCiudad(const PerfilDificultad &perfil)
    : Nivel(ANCHO_CIUDAD, ALTO_CIUDAD, TIEMPO_CIUDAD)
{
    this->perfil = perfil;
    horaAplicada = false;
    tiempoAviso = 0;
    goddard = nullptr;
    memoriaGuardada = false;
    // la hora gaviria cae en algun momento de la segunda mitad de la noche
    momentoHoraGaviria = TIEMPO_CIUDAD * 0.5f
                         + QRandomGenerator::global()->bounded(int(TIEMPO_CIUDAD * 0.3f));
    armarCiudad();
}

// centro del cruce de calles que queda en esa columna y fila
Vector2D NivelCiudad::esquina(int columna, int fila) const
{
    return Vector2D(ANCHO_CALLE / 2 + columna * (ANCHO_MANZANA + ANCHO_CALLE),
                    ANCHO_CALLE / 2 + fila * (ALTO_MANZANA + ANCHO_CALLE));
}

void NivelCiudad::armarCiudad()
{
    for (int fila = 0; fila < FILAS_MANZANAS; fila++) {
        for (int columna = 0; columna < COLUMNAS_MANZANAS; columna++) {
            edificios.append(QRectF(ANCHO_CALLE + columna * (ANCHO_MANZANA + ANCHO_CALLE),
                                    ANCHO_CALLE + fila * (ALTO_MANZANA + ANCHO_CALLE),
                                    ANCHO_MANZANA, ALTO_MANZANA));
        }
    }

    // un transformador en cada barrio
    QVector<Vector2D> sitios;
    sitios.append(esquina(1, 0));
    sitios.append(esquina(4, 1));
    sitios.append(esquina(0, 2));
    sitios.append(esquina(3, 3));
    for (int i = 0; i < sitios.size(); i++) {
        Transformador *nuevo = new Transformador(sitios[i].x - 18, sitios[i].y - 18,
                                                 perfil.tiempoDescarga);
        transformadores.append(nuevo);
        agregar(nuevo);
    }

    // cada ladron le da la vuelta a unas manzanas
    QVector<Vector2D> ronda1;
    ronda1 << esquina(1, 1) << esquina(3, 1) << esquina(3, 2) << esquina(1, 2);
    QVector<Vector2D> ronda2;
    ronda2 << esquina(0, 3) << esquina(2, 3) << esquina(2, 1) << esquina(0, 1);
    QVector<Vector2D> ronda3;
    ronda3 << esquina(4, 3) << esquina(4, 0) << esquina(3, 0) << esquina(3, 3);

    ladrones.append(new Ladron(ronda1, perfil.visionLadron));
    ladrones.append(new Ladron(ronda2, perfil.visionLadron));
    ladrones.append(new Ladron(ronda3, perfil.visionLadron));
    for (int i = 0; i < ladrones.size(); i++) {
        agregar(ladrones[i]);
    }

    Vector2D inicio = esquina(0, 0);
    jimmy = new Jimmy(inicio.x - 16, inicio.y - 16);
    jimmy->usarPatineta(perfil.friccionPatineta);
    agregar(jimmy);

    goddard = new Goddard(inicio.x - 50, inicio.y - 12, perfil.radioGoddard,
                          perfil.aprendizajeGoddard);
    agregar(goddard);
    // goddard se acuerda de lo que aprendio en las partidas anteriores
    try {
        goddard->cargarMemoria(rutaMemoria());
    } catch (const std::runtime_error &) {
        // si el archivo esta dañado arranca de cero, no vale la pena tumbar el juego
        goddard->olvidarTodo();
    }
}

QString NivelCiudad::rutaMemoria() const
{
    return QCoreApplication::applicationDirPath() + "/memoria_goddard.txt";
}

void NivelCiudad::guardarMemoriaGoddard()
{
    if (memoriaGuardada) {
        return;
    }
    memoriaGuardada = true;
    try {
        goddard->guardarMemoria(rutaMemoria());
    } catch (const std::runtime_error &) {
        // si no se pudo escribir simplemente no queda guardado
    }
}

void NivelCiudad::actualizar(float dt, const Controles &controles)
{
    if (estado != JUGANDO) {
        return;
    }

    moverJimmy(controles);
    darOrdenesLadrones();
    goddard->ciclo(*jimmy, ladrones, transformadores, dt);

    // se guarda donde estaban para poder devolverlos si se meten en un edificio
    Vector2D jimmyAntes(jimmy->getX(), jimmy->getY());
    QVector<Vector2D> ladronesAntes;
    for (int i = 0; i < ladrones.size(); i++) {
        ladronesAntes.append(Vector2D(ladrones[i]->getX(), ladrones[i]->getY()));
    }

    moverEntidades(dt, jimmy->factorTiempo());

    bool enX = false;
    bool enY = false;
    frenarEnParedes(jimmy, jimmyAntes, enX, enY);
    // al chocar pierde la velocidad que llevaba contra la pared
    Vector2D velocidad = jimmy->getVelocidad();
    if (enX) {
        velocidad.x = 0;
    }
    if (enY) {
        velocidad.y = 0;
    }
    jimmy->setVelocidad(velocidad.x, velocidad.y);

    for (int i = 0; i < ladrones.size(); i++) {
        enX = false;
        enY = false;
        frenarEnParedes(ladrones[i], ladronesAntes[i], enX, enY);
        ladrones[i]->chocoConPared(enX, enY);
    }

    revisarTransformadores();
    revisarLadrones();
    revisarHoraGaviria();

    if (tiempoAviso > 0) {
        tiempoAviso -= dt;
    }
    if (estado == JUGANDO && tiempoRestante() <= 0) {
        estado = PERDIDO;
    }
    // al terminar la partida, gane o pierda, se guarda lo que aprendio goddard
    if (estado != JUGANDO) {
        guardarMemoriaGoddard();
    }
}

void NivelCiudad::moverJimmy(const Controles &controles)
{
    if (controles.genio) {
        jimmy->activarGenio();
    }
    int direccionX = 0;
    int direccionY = 0;
    if (controles.izquierda) {
        direccionX--;
    }
    if (controles.derecha) {
        direccionX++;
    }
    if (controles.arriba) {
        direccionY--;
    }
    if (controles.abajo) {
        direccionY++;
    }
    jimmy->acelerar(direccionX, direccionY);
}

void NivelCiudad::darOrdenesLadrones()
{
    for (int i = 0; i < ladrones.size(); i++) {
        ladrones[i]->mirar(*jimmy);
    }
    if (!perfil.ladronesSabotean) {
        return;
    }
    // en dificil, el ladron que este mas cerca va por el transformador que se esta cargando
    for (int t = 0; t < transformadores.size(); t++) {
        if (!transformadores[t]->estaCargando()) {
            continue;
        }
        Ladron *masCercano = nullptr;
        float menor = 0;
        for (int i = 0; i < ladrones.size(); i++) {
            if (!ladrones[i]->puedeMolestar()) {
                continue;
            }
            float d = distancia(ladrones[i], transformadores[t]);
            if (masCercano == nullptr || d < menor) {
                masCercano = ladrones[i];
                menor = d;
            }
        }
        if (masCercano != nullptr) {
            masCercano->irA(Vector2D(transformadores[t]->getX() + transformadores[t]->getAncho() / 2,
                                     transformadores[t]->getY() + transformadores[t]->getAlto() / 2));
        }
    }
}

void NivelCiudad::frenarEnParedes(Entidad *entidad, Vector2D antes, bool &enX, bool &enY)
{
    float x = entidad->getX();
    float y = entidad->getY();

    // bordes de la ciudad
    if (x < 0) {
        x = 0;
        enX = true;
    }
    if (x + entidad->getAncho() > anchoMundo) {
        x = anchoMundo - entidad->getAncho();
        enX = true;
    }
    if (y < 0) {
        y = 0;
        enY = true;
    }
    if (y + entidad->getAlto() > altoMundo) {
        y = altoMundo - entidad->getAlto();
        enY = true;
    }

    // se prueba un eje a la vez para que pueda deslizarse por la pared
    entidad->setPosicion(x, antes.y);
    if (tocaEdificio(entidad)) {
        x = antes.x;
        enX = true;
    }
    entidad->setPosicion(x, y);
    if (tocaEdificio(entidad)) {
        y = antes.y;
        enY = true;
    }
    entidad->setPosicion(x, y);
}

bool NivelCiudad::tocaEdificio(const Entidad *entidad) const
{
    QRectF caja(entidad->getX(), entidad->getY(), entidad->getAncho(), entidad->getAlto());
    for (int i = 0; i < edificios.size(); i++) {
        if (edificios[i].intersects(caja)) {
            return true;
        }
    }
    return false;
}

void NivelCiudad::revisarTransformadores()
{
    int listos = 0;
    for (int i = 0; i < transformadores.size(); i++) {
        Transformador *transformador = transformadores[i];
        bool yaEstaba = transformador->estaListo();

        transformador->conectar(distancia(jimmy, transformador) < DISTANCIA_CARGA);

        // un ladron al lado no deja cargar
        for (int j = 0; j < ladrones.size(); j++) {
            if (ladrones[j]->puedeMolestar()
                && distancia(ladrones[j], transformador) < DISTANCIA_SABOTAJE) {
                transformador->interrumpir(BLOQUEO_SABOTAJE);
            }
        }

        if (transformador->estaListo()) {
            listos++;
            if (!yaEstaba) {
                jimmy->recargarBateria(BATERIA_PREMIO);
            }
        }
    }
    if (listos == transformadores.size()) {
        estado = GANADO;
    }
}

void NivelCiudad::revisarLadrones()
{
    for (int i = 0; i < ladrones.size(); i++) {
        if (!ladrones[i]->puedeMolestar() || !jimmy->chocaCon(*ladrones[i])) {
            continue;
        }
        if (jimmy->enModoGenio()) {
            // en modo genio jimmy es el que gana
            ladrones[i]->aturdir(ATURDIDO_GENIO);
        } else if (!jimmy->esInmune()) {
            jimmy->perderBateria(BATERIA_ROBADA);
            jimmy->volverInmune(TIEMPO_INMUNE);
            ladrones[i]->retirarse();
        }
    }
}

void NivelCiudad::revisarHoraGaviria()
{
    if (horaAplicada || tiempo < momentoHoraGaviria) {
        return;
    }
    // el gobierno adelanta el reloj y la noche se acorta de golpe
    tiempo += ADELANTO_HORA;
    horaAplicada = true;
    tiempoAviso = DURACION_AVISO;
}

float NivelCiudad::distancia(const Entidad *a, const Entidad *b) const
{
    float dx = (a->getX() + a->getAncho() / 2) - (b->getX() + b->getAncho() / 2);
    float dy = (a->getY() + a->getAlto() / 2) - (b->getY() + b->getAlto() / 2);
    return std::sqrt(dx * dx + dy * dy);
}

const QVector<QRectF> &NivelCiudad::getEdificios() const
{
    return edificios;
}

const QVector<Transformador *> &NivelCiudad::getTransformadores() const
{
    return transformadores;
}

const QVector<Ladron *> &NivelCiudad::getLadrones() const
{
    return ladrones;
}

Goddard *NivelCiudad::getGoddard() const
{
    return goddard;
}

int NivelCiudad::transformadoresListos() const
{
    int listos = 0;
    for (int i = 0; i < transformadores.size(); i++) {
        if (transformadores[i]->estaListo()) {
            listos++;
        }
    }
    return listos;
}

float NivelCiudad::radioLuz() const
{
    // con menos bateria la linterna alumbra menos
    return 80 + 1.4f * jimmy->getBateria();
}

bool NivelCiudad::mostrarAvisoHora() const
{
    return tiempoAviso > 0;
}

QString NivelCiudad::getNombreDificultad() const
{
    return perfil.nombre;
}
