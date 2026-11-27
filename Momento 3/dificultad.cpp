#include "dificultad.h"

#include <stdexcept>

PerfilDificultad crearPerfil(int dificultad)
{
    PerfilDificultad perfil;

    if (dificultad == 1) {
        perfil.nombre = "facil";
        perfil.friccionPatineta = 200;
        perfil.visionLadron = 130;
        perfil.ladronesSabotean = false;
        perfil.tiempoDescarga = 8;
        perfil.radioGoddard = 320;
        perfil.aprendizajeGoddard = 0.5f;
    } else if (dificultad == 2) {
        perfil.nombre = "normal";
        perfil.friccionPatineta = 115;
        perfil.visionLadron = 190;
        perfil.ladronesSabotean = false;
        perfil.tiempoDescarga = 5;
        perfil.radioGoddard = 260;
        perfil.aprendizajeGoddard = 0.3f;
    } else if (dificultad == 3) {
        perfil.nombre = "dificil";
        perfil.friccionPatineta = 65;
        perfil.visionLadron = 240;
        perfil.ladronesSabotean = true;
        perfil.tiempoDescarga = 3;
        perfil.radioGoddard = 200;
        perfil.aprendizajeGoddard = 0.15f;
    } else {
        throw std::invalid_argument("la dificultad tiene que ser 1, 2 o 3");
    }

    return perfil;
}
