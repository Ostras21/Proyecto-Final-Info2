#include "gancho.h"

#include <cmath>

const float LADO_GANCHO = 22;
const float FUERZA_COLUMPIO = 2.2f;
const float ANGULO_MAXIMO = 1.15f;

Gancho::Gancho(float xPivote, float yPivote, float largo, float anguloInicial)
    : Entidad("gancho", xPivote, yPivote, LADO_GANCHO, LADO_GANCHO),
      pivote(xPivote, yPivote)
{
    this->largo = largo;
    gravedad = 1400;
    friccion = 0.002f;
    angulo = anguloInicial;
    velAngular = 0;
    empuje = 0;
    actualizar(0);
}

void Gancho::actualizar(float dt)
{
    // pendulo: aceleracion = -(g / L) * sen(angulo) - friccion * velocidad
    float aceleracion = -(gravedad / largo) * std::sin(angulo) - friccion * velAngular;
    if (std::fabs(angulo) < ANGULO_MAXIMO) {
        aceleracion += empuje;
    }
    velAngular += aceleracion * dt;
    angulo += velAngular * dt;
    empuje = 0;

    Vector2D punta = getPunta();
    pos.x = punta.x - ancho / 2;
    pos.y = punta.y - alto / 2;
}

void Gancho::empujar(int direccion)
{
    empuje = direccion * FUERZA_COLUMPIO;
}

void Gancho::recibirImpulso(float velocidadX)
{
    // cuando jimmy se agarra corriendo, el gancho se lleva parte de ese envion
    velAngular += 0.4f * velocidadX / largo;
}

Vector2D Gancho::getPivote() const
{
    return pivote;
}

Vector2D Gancho::getPunta() const
{
    return Vector2D(pivote.x + largo * std::sin(angulo),
                    pivote.y + largo * std::cos(angulo));
}

Vector2D Gancho::velocidadPunta() const
{
    // velocidad tangencial = L * velocidad angular
    return Vector2D(largo * velAngular * std::cos(angulo),
                    -largo * velAngular * std::sin(angulo));
}
