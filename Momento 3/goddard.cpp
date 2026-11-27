#include "goddard.h"
#include "jimmy.h"
#include "ladron.h"
#include "transformador.h"

#include <QFile>
#include <QTextStream>
#include <cmath>
#include <stdexcept>

// el mapa de peligro parte la ciudad en cuadros de este tamaño
const float LADO_CELDA = 120;
const int COLUMNAS_MAPA = 16;
const int FILAS_MAPA = 9;

const float DURACION_ACCION = 0.8f;
const float LUZ_GODDARD = 115;
const float DISTANCIA_GUIA = 150;
const float TIEMPO_DISTRAIDO = 2.5f;
const float BATERIA_BAJA_DESDE = 40;
const float DESCANSO_GODDARD = 6;

Goddard::Goddard(float x, float y, float radio, float aprendizaje)
    : Entidad("goddard", x, y, 24, 24)
{
    if (radio <= 0) {
        throw std::invalid_argument("el radio de goddard debe ser mayor que cero");
    }
    if (aprendizaje <= 0 || aprendizaje > 1) {
        throw std::invalid_argument("la tasa de aprendizaje debe estar entre 0 y 1");
    }
    this->radio = radio;
    this->aprendizaje = aprendizaje;
    rapidez = 235;
    bateriaJimmy = 100;
    bateriaAnterior = 100;
    ladronCercano = nullptr;
    hayTransformador = false;
    tiempoAccion = 0;
    cansancio = 0;
    tocaDecidir = true;
    huboRobo = false;
    logroDistraer = false;
    distanciaInicial = 0;
    decision.accion = SEGUIR;
    decision.puntaje = 0;
    destino = Vector2D(x, y);
    olvidarTodo();
}

void Goddard::olvidarTodo()
{
    // arranca sin preferencias y sin zonas peligrosas
    for (int i = 0; i < CANTIDAD_ACCIONES; i++) {
        pesos[i] = 0.5f;
    }
    mapaPeligro.clear();
    for (int fila = 0; fila < FILAS_MAPA; fila++) {
        mapaPeligro.append(QVector<float>(COLUMNAS_MAPA, 0));
    }
}

void Goddard::ciclo(const Jimmy &jimmy, const QVector<Ladron *> &ladrones,
                    const QVector<Transformador *> &transformadores, float dt)
{
    if (cansancio > 0) {
        cansancio -= dt;
    }

    percibir(jimmy, ladrones, transformadores);

    if (tocaDecidir) {
        razonar();
        tocaDecidir = false;
        tiempoAccion = 0;
    }

    actuar();

    // cuando termina la accion mira como le fue y aprende de eso
    tiempoAccion += dt;
    if (tiempoAccion >= DURACION_ACCION) {
        aprender();
        tocaDecidir = true;
    }
}

// PASO 1: mirar que esta pasando alrededor
void Goddard::percibir(const Jimmy &jimmy, const QVector<Ladron *> &ladrones,
                       const QVector<Transformador *> &transformadores)
{
    estimulos.clear();
    posJimmy = Vector2D(jimmy.getX() + jimmy.getAncho() / 2, jimmy.getY() + jimmy.getAlto() / 2);
    bateriaJimmy = jimmy.getBateria();
    Vector2D aqui(pos.x + ancho / 2, pos.y + alto / 2);

    // el ladron mas cercano a jimmy de los que goddard alcanza a notar
    ladronCercano = nullptr;
    float menor = radio;
    for (int i = 0; i < ladrones.size(); i++) {
        Vector2D posLadron(ladrones[i]->getX() + ladrones[i]->getAncho() / 2,
                           ladrones[i]->getY() + ladrones[i]->getAlto() / 2);
        if (!ladrones[i]->puedeMolestar() || distancia(aqui, posLadron) > radio) {
            continue;
        }
        float d = distancia(posJimmy, posLadron);
        if (d < menor) {
            menor = d;
            ladronCercano = ladrones[i];
        }
    }
    if (ladronCercano != nullptr) {
        Estimulo e;
        e.tipo = LADRON_CERCA;
        e.posicion = Vector2D(ladronCercano->getX() + ladronCercano->getAncho() / 2,
                              ladronCercano->getY() + ladronCercano->getAlto() / 2);
        e.intensidad = 1 - menor / radio;
        estimulos.append(e);
    }

    // el transformador sin arreglar que le quede mas cerca a jimmy
    hayTransformador = false;
    float menorT = 0;
    for (int i = 0; i < transformadores.size(); i++) {
        if (transformadores[i]->estaListo()) {
            continue;
        }
        Vector2D posT(transformadores[i]->getX() + transformadores[i]->getAncho() / 2,
                      transformadores[i]->getY() + transformadores[i]->getAlto() / 2);
        float d = distancia(posJimmy, posT);
        if (!hayTransformador || d < menorT) {
            hayTransformador = true;
            menorT = d;
            posTransformador = posT;
        }
    }
    if (hayTransformador) {
        Estimulo e;
        e.tipo = TRANSFORMADOR_PENDIENTE;
        e.posicion = posTransformador;
        // si jimmy ya llego al transformador no hace falta guiarlo
        e.intensidad = 0.4f;
        if (menorT < 90) {
            e.intensidad = 0.1f;
        }
        estimulos.append(e);
    }

    if (bateriaJimmy < BATERIA_BAJA_DESDE) {
        Estimulo e;
        e.tipo = BATERIA_BAJA;
        e.posicion = posJimmy;
        e.intensidad = 1 - bateriaJimmy / BATERIA_BAJA_DESDE;
        estimulos.append(e);
    }

    // si la bateria bajo de golpe es que lo acaban de robar
    if (bateriaAnterior - bateriaJimmy > 10) {
        Estimulo e;
        e.tipo = JIMMY_ROBADO;
        e.posicion = posJimmy;
        e.intensidad = 1;
        estimulos.append(e);
        huboRobo = true;
    }
    bateriaAnterior = bateriaJimmy;
}

// PASO 2: escoger que hacer
void Goddard::razonar()
{
    // cada accion arranca con la urgencia que le dan los estimulos
    float urgencia[CANTIDAD_ACCIONES] = {0.3f, 0, 0, 0};
    Vector2D objetivo[CANTIDAD_ACCIONES] = {posJimmy, posJimmy, posJimmy, posJimmy};

    for (int i = 0; i < estimulos.size(); i++) {
        const Estimulo &e = estimulos[i];
        if (e.tipo == LADRON_CERCA) {
            // en las zonas donde ya han robado a jimmy avisa con mas ganas
            urgencia[ALERTAR] = e.intensidad + 0.5f * peligroEn(posJimmy);
            urgencia[INTERPONERSE] = e.intensidad * 0.7f;
            if (ladronCercano->estaPersiguiendo()) {
                urgencia[INTERPONERSE] = e.intensidad * 1.2f;
            }
            if (cansancio > 0) {
                urgencia[INTERPONERSE] = 0;
            }
            objetivo[INTERPONERSE] = e.posicion;
        } else if (e.tipo == TRANSFORMADOR_PENDIENTE) {
            urgencia[ILUMINAR] = e.intensidad;
            objetivo[ILUMINAR] = e.posicion;
        } else if (e.tipo == BATERIA_BAJA) {
            // con poca bateria es mejor quedarse al lado para alumbrarlo
            urgencia[SEGUIR] += 0.5f * e.intensidad;
        }
    }

    // gana la accion con mejor puntaje, que mezcla la urgencia con lo aprendido
    decision.accion = SEGUIR;
    decision.objetivo = objetivo[SEGUIR];
    decision.puntaje = puntajeDe(SEGUIR, urgencia[SEGUIR]);
    for (int i = 1; i < CANTIDAD_ACCIONES; i++) {
        float puntaje = puntajeDe(TipoAccion(i), urgencia[i]);
        if (puntaje > decision.puntaje) {
            decision.accion = TipoAccion(i);
            decision.objetivo = objetivo[i];
            decision.puntaje = puntaje;
        }
    }

    // datos para poder evaluar despues como salio
    logroDistraer = false;
    huboRobo = false;
    distanciaInicial = distancia(posJimmy, posTransformador);
}

float Goddard::puntajeDe(TipoAccion accion, float urgencia) const
{
    return urgencia * (0.5f + pesos[accion]);
}

// PASO 3: hacer lo que decidio
void Goddard::actuar()
{
    if (decision.accion == SEGUIR) {
        // va un poquito atras de jimmy
        destino = Vector2D(posJimmy.x - 40, posJimmy.y - 40);
    } else if (decision.accion == ALERTAR) {
        // se queda con jimmy y con el ladrido deja ver al ladron en la oscuridad
        destino = Vector2D(posJimmy.x - 40, posJimmy.y - 40);
        if (ladronCercano != nullptr) {
            ladronCercano->descubrir(0.5f);
        }
    } else if (decision.accion == ILUMINAR) {
        // se adelanta hacia el transformador para alumbrar el camino
        float dx = posTransformador.x - posJimmy.x;
        float dy = posTransformador.y - posJimmy.y;
        float d = std::sqrt(dx * dx + dy * dy);
        if (d < DISTANCIA_GUIA) {
            destino = posTransformador;
        } else {
            destino = Vector2D(posJimmy.x + dx / d * DISTANCIA_GUIA,
                               posJimmy.y + dy / d * DISTANCIA_GUIA);
        }
    } else {
        // se le atraviesa al ladron y si lo alcanza lo distrae un rato
        if (ladronCercano != nullptr) {
            destino = Vector2D(ladronCercano->getX() + ladronCercano->getAncho() / 2,
                               ladronCercano->getY() + ladronCercano->getAlto() / 2);
            ladronCercano->descubrir(0.5f);
            if (ladronCercano->puedeMolestar() && chocaCon(*ladronCercano)) {
                ladronCercano->aturdir(TIEMPO_DISTRAIDO);
                logroDistraer = true;
                cansancio = DESCANSO_GODDARD;
            }
        } else {
            destino = decision.objetivo;
        }
    }
}

// PASO 4: mirar como salio y ajustar
void Goddard::aprender()
{
    // recompensa de 0 a 1 segun la accion que habia escogido
    float recompensa = 0.5f;
    if (decision.accion == ALERTAR) {
        recompensa = 1;
    } else if (decision.accion == INTERPONERSE) {
        recompensa = 0.3f;
        if (logroDistraer) {
            recompensa = 1;
        }
    } else if (decision.accion == ILUMINAR) {
        // sirvio si jimmy se acerco al transformador
        recompensa = 0.2f;
        if (distanciaInicial - distancia(posJimmy, posTransformador) > 25
            || distancia(posJimmy, posTransformador) < 80) {
            recompensa = 1;
        }
    }
    // si de todas formas robaron a jimmy, la accion no sirvio
    if (huboRobo) {
        recompensa = 0;
    }

    // w = w + alfa * (r - w)
    float &peso = pesos[decision.accion];
    peso = peso + aprendizaje * (recompensa - peso);

    // y se acuerda de donde fue el robo
    if (huboRobo) {
        int columna = int(posJimmy.x / LADO_CELDA);
        int fila = int(posJimmy.y / LADO_CELDA);
        if (fila >= 0 && fila < FILAS_MAPA && columna >= 0 && columna < COLUMNAS_MAPA) {
            mapaPeligro[fila][columna] += 0.34f;
            if (mapaPeligro[fila][columna] > 1) {
                mapaPeligro[fila][columna] = 1;
            }
        }
    }
}

void Goddard::actualizar(float dt)
{
    // vuela bajito hacia donde quedo de ir, por eso no se choca con los edificios
    float dx = destino.x - (pos.x + ancho / 2);
    float dy = destino.y - (pos.y + alto / 2);
    float d = std::sqrt(dx * dx + dy * dy);
    if (d < 4) {
        return;
    }
    float paso = rapidez * dt;
    if (paso > d) {
        paso = d;
    }
    pos.x += dx / d * paso;
    pos.y += dy / d * paso;
}

bool Goddard::cargarMemoria(const QString &ruta)
{
    QFile archivo(ruta);
    if (!archivo.exists()) {
        return false;
    }
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("no se pudo abrir la memoria de goddard");
    }

    // primero los 4 pesos y despues el mapa fila por fila
    QTextStream entrada(&archivo);
    QVector<float> numeros;
    while (!entrada.atEnd()) {
        float numero;
        entrada >> numero;
        if (entrada.status() != QTextStream::Ok) {
            break;
        }
        numeros.append(numero);
    }
    archivo.close();

    if (numeros.size() != CANTIDAD_ACCIONES + FILAS_MAPA * COLUMNAS_MAPA) {
        throw std::runtime_error("la memoria de goddard esta incompleta");
    }
    for (int i = 0; i < numeros.size(); i++) {
        if (numeros[i] < 0 || numeros[i] > 1) {
            throw std::runtime_error("la memoria de goddard tiene valores que no sirven");
        }
    }

    for (int i = 0; i < CANTIDAD_ACCIONES; i++) {
        pesos[i] = numeros[i];
    }
    for (int fila = 0; fila < FILAS_MAPA; fila++) {
        for (int columna = 0; columna < COLUMNAS_MAPA; columna++) {
            mapaPeligro[fila][columna] = numeros[CANTIDAD_ACCIONES + fila * COLUMNAS_MAPA + columna];
        }
    }
    return true;
}

void Goddard::guardarMemoria(const QString &ruta) const
{
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error("no se pudo guardar la memoria de goddard");
    }
    QTextStream salida(&archivo);
    for (int i = 0; i < CANTIDAD_ACCIONES; i++) {
        salida << pesos[i] << " ";
    }
    salida << "\n";
    for (int fila = 0; fila < FILAS_MAPA; fila++) {
        for (int columna = 0; columna < COLUMNAS_MAPA; columna++) {
            salida << mapaPeligro[fila][columna] << " ";
        }
        salida << "\n";
    }
    archivo.close();
}

TipoAccion Goddard::getAccion() const
{
    return decision.accion;
}

float Goddard::getPeso(TipoAccion accion) const
{
    return pesos[accion];
}

float Goddard::radioLuz() const
{
    return LUZ_GODDARD;
}

float Goddard::peligroEn(Vector2D punto) const
{
    int columna = int(punto.x / LADO_CELDA);
    int fila = int(punto.y / LADO_CELDA);
    if (fila < 0 || fila >= FILAS_MAPA || columna < 0 || columna >= COLUMNAS_MAPA) {
        return 0;
    }
    return mapaPeligro[fila][columna];
}

float Goddard::distancia(Vector2D a, Vector2D b) const
{
    return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}
