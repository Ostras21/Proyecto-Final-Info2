#include "jimmy.h"

#include <cmath>
#include <stdexcept>

// que tanto puede corregir el rumbo en el aire despues de soltarse
const float CONTROL_AIRE = 350;
const float DURACION_GENIO = 6;
const float DURACION_DOLOR = 4;
const float ESPERA_GENIO = 8;
// velocidad a la que se estabiliza la patineta
const float RAPIDEZ_PATINETA = 260;
const float GASTO_BATERIA = 0.12f;

Jimmy::Jimmy(float x, float y)
    : Entidad("jimmy", x, y, 32, 48)
{
    masa = 40;
    carga = 0;
    gravedad = 1400;
    impulso = 26000;
    rapidez = 220;
    piezas = 0;
    vidas = 3;
    tiempoGenio = 0;
    dolorCabeza = 0;
    esperaGenio = 0;
    tiempoInmune = 0;
    enPatineta = false;
    friccion = 0;
    fuerzaMotor = 0;
    bateria = 100;
    enSuelo = false;
    colgado = false;
    lanzado = false;
    direccion = 0;
}

void Jimmy::actualizar(float dt)
{
    // primero el genio, luego el dolor de cabeza y luego la espera
    if (tiempoGenio > 0) {
        tiempoGenio -= dt;
        if (tiempoGenio <= 0) {
            tiempoGenio = 0;
            dolorCabeza = DURACION_DOLOR;
        }
    } else if (dolorCabeza > 0) {
        dolorCabeza -= dt;
        if (dolorCabeza <= 0) {
            dolorCabeza = 0;
            esperaGenio = ESPERA_GENIO;
        }
    } else if (esperaGenio > 0) {
        esperaGenio -= dt;
    }
    if (tiempoInmune > 0) {
        tiempoInmune -= dt;
    }

    if (enPatineta) {
        // segunda ley de newton con friccion: m * a = F - b * v
        // por eso no arranca ni frena de una
        float fuerza = fuerzaMotor;
        if (bateria <= 0 || conDolorDeCabeza()) {
            fuerza *= 0.6f;
        }
        float ax = (fuerza * empuje.x - friccion * vel.x) / masaTotal();
        float ay = (fuerza * empuje.y - friccion * vel.y) / masaTotal();
        vel.x += ax * dt;
        vel.y += ay * dt;
        pos.x += vel.x * dt;
        pos.y += vel.y * dt;

        bateria -= GASTO_BATERIA * dt;
        if (bateria < 0) {
            bateria = 0;
        }
        return;
    }

    // colgado lo mueve el gancho
    if (colgado) {
        return;
    }
    // movimiento parabolico: en x va parejo y en y lo jala la gravedad
    if (!enSuelo) {
        vel.y += gravedad * dt;
    }
    if (lanzado) {
        vel.x += direccion * CONTROL_AIRE * dt;
    }
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}

void Jimmy::caminar(int direccion)
{
    this->direccion = direccion;
    if (colgado || lanzado) {
        return;
    }
    vel.x = direccion * rapidezActual();
}

void Jimmy::saltar()
{
    if (!enSuelo) {
        return;
    }
    // entre mas piezas cargue, menos alto salta
    vel.y = -velocidadSalto();
    enSuelo = false;
}

void Jimmy::aterrizar(float ySuelo)
{
    pos.y = ySuelo - alto;
    vel.y = 0;
    enSuelo = true;
    lanzado = false;
}

void Jimmy::caer()
{
    enSuelo = false;
}

void Jimmy::colgarse()
{
    colgado = true;
    enSuelo = false;
    lanzado = false;
    vel.x = 0;
    vel.y = 0;
}

void Jimmy::soltarse(Vector2D velocidadSalida)
{
    colgado = false;
    lanzado = true;
    vel = velocidadSalida;
}

void Jimmy::reaparecer(float x, float y)
{
    pos.x = x;
    pos.y = y;
    vel.x = 0;
    vel.y = 0;
    enSuelo = false;
    colgado = false;
    lanzado = false;
}

void Jimmy::recogerPieza(float masaPieza)
{
    piezas++;
    carga += masaPieza;
}

void Jimmy::soltarPieza(float masaPieza)
{
    if (piezas == 0) {
        return;
    }
    piezas--;
    carga -= masaPieza;
}

int Jimmy::entregarPiezas()
{
    int entregadas = piezas;
    piezas = 0;
    carga = 0;
    return entregadas;
}

int Jimmy::getPiezas() const
{
    return piezas;
}

float Jimmy::masaTotal() const
{
    return masa + carga;
}

bool Jimmy::estaEnSuelo() const
{
    return enSuelo;
}

bool Jimmy::estaColgado() const
{
    return colgado;
}

void Jimmy::activarGenio()
{
    if (genioListo()) {
        tiempoGenio = DURACION_GENIO;
    }
}

bool Jimmy::enModoGenio() const
{
    return tiempoGenio > 0;
}

bool Jimmy::conDolorDeCabeza() const
{
    return dolorCabeza > 0;
}

bool Jimmy::genioListo() const
{
    return tiempoGenio <= 0 && dolorCabeza <= 0 && esperaGenio <= 0;
}

float Jimmy::cargaGenio() const
{
    if (enModoGenio()) {
        // mientras lo usa se va gastando
        return tiempoGenio / DURACION_GENIO;
    }
    if (conDolorDeCabeza()) {
        return 0;
    }
    return 1 - esperaGenio / ESPERA_GENIO;
}

float Jimmy::factorTiempo() const
{
    // en modo genio todo lo demas va a la mitad de velocidad
    if (enModoGenio()) {
        return 0.5f;
    }
    return 1;
}

void Jimmy::perderVida()
{
    if (vidas > 0) {
        vidas--;
    }
}

void Jimmy::volverInmune(float segundos)
{
    tiempoInmune = segundos;
}

bool Jimmy::esInmune() const
{
    return tiempoInmune > 0;
}

int Jimmy::getVidas() const
{
    return vidas;
}

float Jimmy::velocidadSalto() const
{
    // v = impulso / masa, por eso cargado salta menos
    return impulso / masaTotal();
}

float Jimmy::rapidezActual() const
{
    // con dolor de cabeza camina mas lento
    if (conDolorDeCabeza()) {
        return rapidez * 0.7f;
    }
    return rapidez;
}

float Jimmy::getGravedad() const
{
    return gravedad;
}

void Jimmy::usarPatineta(float friccion)
{
    if (friccion <= 0) {
        throw std::invalid_argument("la friccion de la patineta debe ser mayor que cero");
    }
    enPatineta = true;
    this->friccion = friccion;
    // la fuerza se escoge para que la velocidad final sea siempre la misma
    fuerzaMotor = friccion * RAPIDEZ_PATINETA;
    // visto desde arriba ocupa un cuadrado
    alto = ancho;
}

void Jimmy::acelerar(int direccionX, int direccionY)
{
    empuje = Vector2D(direccionX, direccionY);
    // en diagonal no debe ir mas rapido
    float largo = std::sqrt(empuje.x * empuje.x + empuje.y * empuje.y);
    if (largo > 0) {
        empuje.x /= largo;
        empuje.y /= largo;
    }
}

void Jimmy::perderBateria(float cantidad)
{
    bateria -= cantidad;
    if (bateria < 0) {
        bateria = 0;
    }
}

void Jimmy::recargarBateria(float cantidad)
{
    bateria += cantidad;
    if (bateria > 100) {
        bateria = 100;
    }
}

float Jimmy::getBateria() const
{
    return bateria;
}
