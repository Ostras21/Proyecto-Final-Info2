#ifndef DIFICULTAD_H
#define DIFICULTAD_H

#include <QString>

// todo lo que cambia en el nivel de la ciudad segun la dificultad escogida
struct PerfilDificultad {
    QString nombre;
    // friccion de la patineta: con menos friccion resbala mas y cuesta frenar
    float friccionPatineta;
    float visionLadron;
    // en dificil el ladron mas cercano va a dañar el transformador que se esta cargando
    bool ladronesSabotean;
    // cuanto se demora en descargarse un transformador que quedo a medias
    float tiempoDescarga;
    float radioGoddard;
    float aprendizajeGoddard;
};

// 1 facil, 2 normal, 3 dificil. con otro numero lanza una excepcion
PerfilDificultad crearPerfil(int dificultad);

#endif // DIFICULTAD_H
