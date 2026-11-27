#ifndef JUEGO_H
#define JUEGO_H

#include "nivel.h"

class NivelEmbalse;
class NivelCiudad;

// lleva la partida: en que nivel va, la dificultad y el puntaje
class Juego
{
public:
    Juego();
    ~Juego();

    void iniciarNivel(int numero);
    void actualizar(float dt, const Controles &controles);

    void setDificultad(int dificultad);
    int getDificultad() const;
    int getNumeroNivel() const;
    int getPuntaje() const;

    Nivel *getNivel() const;
    // devuelven nullptr si ese no es el nivel que se esta jugando
    NivelEmbalse *getEmbalse() const;
    NivelCiudad *getCiudad() const;

private:
    // no se copia porque tiene memoria dinamica
    Juego(const Juego &otro);
    Juego &operator=(const Juego &otro);

    Nivel *nivel;
    NivelEmbalse *embalse;
    NivelCiudad *ciudad;
    int numeroNivel;
    int dificultad;
    int puntaje;
    bool puntajeSumado;
};

#endif // JUEGO_H
