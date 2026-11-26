#ifndef JIMMY_H
#define JIMMY_H

#include "entidad.h"

class Jimmy : public Entidad
{
public:
    Jimmy(float x, float y);

    void actualizar(float dt) override;

    // -1 izquierda, 0 quieto, 1 derecha
    void caminar(int direccion);
    void saltar();
    void aterrizar(float ySuelo);
    void caer();

    void colgarse();
    void soltarse(Vector2D velocidadSalida);
    void reaparecer(float x, float y);

    void recogerPieza(float masaPieza);
    void soltarPieza(float masaPieza);
    int entregarPiezas();

    // momento de genio: el mundo va mas lento un rato y despues le duele la cabeza
    void activarGenio();
    bool enModoGenio() const;
    bool conDolorDeCabeza() const;
    bool genioListo() const;
    float factorTiempo() const;

    void perderVida();
    void volverInmune(float segundos);
    bool esInmune() const;
    int getVidas() const;

    float velocidadSalto() const;
    float rapidezActual() const;
    float getGravedad() const;

    int getPiezas() const;
    float masaTotal() const;
    bool estaEnSuelo() const;
    bool estaColgado() const;

private:
    float masa;
    float carga;
    float gravedad;
    float impulso;
    float rapidez;
    int piezas;
    int vidas;
    float tiempoGenio;
    float dolorCabeza;
    float esperaGenio;
    float tiempoInmune;
    bool enSuelo;
    bool colgado;
    // cuando sale volando de un gancho solo puede corregir un poco en el aire
    bool lanzado;
    int direccion;
};

#endif // JIMMY_H
