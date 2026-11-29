#include "nivelembalse.h"
#include "jimmy.h"
#include "plataforma.h"
#include "gancho.h"
#include "gallinazo.h"

const float ANCHO_EMBALSE = 3600;
const float ALTO_EMBALSE = 540;
const float TIEMPO_EMBALSE = 180;
const float Y_ORILLA = 380;
const float Y_AGUA_INICIAL = 400;
const float Y_AGUA_FINAL = 470;
// la balsa sobresale esto del agua
const float BORDE_BALSA = 10;
// si los pies se hunden mas que esto, jimmy se va al agua
const float PROFUNDIDAD_MAXIMA = 36;
const float X_CASA = 3300;
const float ANCHO_CASA = 140;
const float ESPERA_GANCHO = 0.5f;
const float TIEMPO_INMUNE = 1.5f;
const float LADO_PIEZA = 22;
// lo que pesa cada pieza del generador
const float MASA_PIEZA = 2;

NivelEmbalse::NivelEmbalse()
    : Nivel(ANCHO_EMBALSE, ALTO_EMBALSE, TIEMPO_EMBALSE)
{
    plataformaActual = nullptr;
    ganchoActual = nullptr;
    yAgua = Y_AGUA_INICIAL;
    tiempoSinGancho = 0;
    piezasEntregadas = 0;
    caidas = 0;
    armarEscenario();
}

void NivelEmbalse::armarEscenario()
{
    // orillas, rocas y estructuras de la represa
    plataformas.append(new Plataforma(0, Y_ORILLA, 400, 160));
    plataformas.append(new Plataforma(830, 370, 180, 170));
    plataformas.append(new Plataforma(1270, 300, 180, 20));
    plataformas.append(new Plataforma(1560, Y_ORILLA, 140, 160));
    plataformas.append(new Plataforma(2140, 370, 160, 170));
    plataformas.append(new Plataforma(2920, Y_ORILLA, 680, 160));

    float yBalsa = Y_AGUA_INICIAL - BORDE_BALSA;
    balsas.append(new Plataforma(470, yBalsa));
    balsas.append(new Plataforma(650, yBalsa));
    balsas.append(new Plataforma(1790, yBalsa));
    balsas.append(new Plataforma(1960, yBalsa));
    balsas.append(new Plataforma(2530, yBalsa));
    balsas.append(new Plataforma(2750, yBalsa));

    ganchos.append(new Gancho(1150, 100, 170, 0.9f));
    ganchos.append(new Gancho(2430, 100, 180, -0.9f));

    piezas.append(new Entidad("turbina", 905, 330, LADO_PIEZA, LADO_PIEZA));
    piezas.append(new Entidad("iman", 1380, 258, LADO_PIEZA, LADO_PIEZA));
    piezas.append(new Entidad("bobina", 1834, 340, LADO_PIEZA, LADO_PIEZA));
    piezas.append(new Entidad("eje", 2500, 300, LADO_PIEZA, LADO_PIEZA));
    piezas.append(new Entidad("carcasa", 2794, 340, LADO_PIEZA, LADO_PIEZA));

    gallinazos.append(new Gallinazo(1650, 2050, 110));
    gallinazos.append(new Gallinazo(2780, 3150, 120));

    for (int i = 0; i < plataformas.size(); i++) {
        agregar(plataformas[i]);
    }
    for (int i = 0; i < balsas.size(); i++) {
        agregar(balsas[i]);
    }
    for (int i = 0; i < ganchos.size(); i++) {
        agregar(ganchos[i]);
    }
    for (int i = 0; i < piezas.size(); i++) {
        agregar(piezas[i]);
    }
    for (int i = 0; i < gallinazos.size(); i++) {
        agregar(gallinazos[i]);
    }

    jimmy = new Jimmy(100, Y_ORILLA - 48);
    agregar(jimmy);
    puntoSeguro = Vector2D(100, Y_ORILLA - 50);
}

void NivelEmbalse::actualizar(float dt, const Controles &controles)
{
    if (estado != JUGANDO) {
        return;
    }

    bajarAgua();
    leerControles(controles);

    float piesAntes = jimmy->getY() + jimmy->getAlto();
    moverEntidades(dt, jimmy->factorTiempo());

    if (ganchoActual != nullptr) {
        // colgado: las manos van en la punta del gancho
        Vector2D punta = ganchoActual->getPunta();
        jimmy->setPosicion(punta.x - jimmy->getAncho() / 2, punta.y);
    } else {
        revisarPlataformas(piesAntes);
        revisarGanchos(dt);
    }

    revisarPiezas();
    revisarGallinazos();

    // que no se salga del mundo por los lados
    if (jimmy->getX() < 0) {
        jimmy->setPosicion(0, jimmy->getY());
    }
    if (jimmy->getX() + jimmy->getAncho() > anchoMundo) {
        jimmy->setPosicion(anchoMundo - jimmy->getAncho(), jimmy->getY());
    }

    revisarAgua();
    revisarEntrega();

    if (estado == JUGANDO && tiempoRestante() <= 0) {
        estado = PERDIDO;
    }
}

void NivelEmbalse::bajarAgua()
{
    // el agua baja parejo durante todo el nivel y las balsas bajan con ella
    float avance = tiempo / tiempoLimite;
    if (avance > 1) {
        avance = 1;
    }
    yAgua = Y_AGUA_INICIAL + (Y_AGUA_FINAL - Y_AGUA_INICIAL) * avance;
    for (int i = 0; i < balsas.size(); i++) {
        balsas[i]->setEquilibrio(yAgua - BORDE_BALSA);
    }
}

void NivelEmbalse::leerControles(const Controles &controles)
{
    if (controles.genio) {
        jimmy->activarGenio();
    }

    int direccion = 0;
    if (controles.izquierda) {
        direccion--;
    }
    if (controles.derecha) {
        direccion++;
    }

    if (ganchoActual != nullptr) {
        ganchoActual->empujar(direccion);
        if (controles.saltar) {
            jimmy->soltarse(ganchoActual->velocidadPunta());
            ganchoActual = nullptr;
            tiempoSinGancho = 0;
        }
        return;
    }

    jimmy->caminar(direccion);
    if (controles.saltar && jimmy->estaEnSuelo()) {
        jimmy->saltar();
        plataformaActual = nullptr;
    }
}

void NivelEmbalse::revisarPlataformas(float piesAntes)
{
    if (jimmy->estaEnSuelo() && plataformaActual != nullptr) {
        // sigue parado: se mueve con la plataforma o se cae si se sale del borde
        float centro = jimmy->getX() + jimmy->getAncho() / 2;
        bool sigueEncima = centro > plataformaActual->getX()
                           && centro < plataformaActual->getX() + plataformaActual->getAncho();
        if (sigueEncima) {
            jimmy->aterrizar(plataformaActual->getY());
        } else {
            jimmy->caer();
            plataformaActual = nullptr;
        }
        return;
    }

    // solo puede aterrizar cuando va bajando
    if (jimmy->getVelocidad().y < 0) {
        return;
    }

    for (int i = 0; i < plataformas.size(); i++) {
        if (intentarAterrizar(plataformas[i], piesAntes)) {
            // las plataformas fijas sirven de punto para reaparecer
            puntoSeguro = Vector2D(plataformas[i]->getX() + plataformas[i]->getAncho() / 2
                                       - jimmy->getAncho() / 2,
                                   plataformas[i]->getY() - jimmy->getAlto() - 2);
            return;
        }
    }

    for (int i = 0; i < balsas.size(); i++) {
        float velocidadCaida = jimmy->getVelocidad().y;
        if (intentarAterrizar(balsas[i], piesAntes)) {
            balsas[i]->recibirGolpe(jimmy->masaTotal(), velocidadCaida);
            return;
        }
    }
}

bool NivelEmbalse::intentarAterrizar(Plataforma *plataforma, float piesAntes)
{
    float centro = jimmy->getX() + jimmy->getAncho() / 2;
    float piesAhora = jimmy->getY() + jimmy->getAlto();

    bool encimaEnX = centro > plataforma->getX()
                     && centro < plataforma->getX() + plataforma->getAncho();
    // venia por encima y ahora ya paso el borde de arriba
    bool cruzoElBorde = piesAntes <= plataforma->getY() + 8 && piesAhora >= plataforma->getY();

    if (encimaEnX && cruzoElBorde) {
        jimmy->aterrizar(plataforma->getY());
        plataformaActual = plataforma;
        return true;
    }
    return false;
}

void NivelEmbalse::revisarGanchos(float dt)
{
    tiempoSinGancho += dt;
    // recien se solto, no lo vuelve a agarrar de una
    if (jimmy->estaEnSuelo() || tiempoSinGancho < ESPERA_GANCHO) {
        return;
    }
    for (int i = 0; i < ganchos.size(); i++) {
        if (jimmy->chocaCon(*ganchos[i])) {
            ganchos[i]->recibirImpulso(jimmy->getVelocidad().x);
            jimmy->colgarse();
            ganchoActual = ganchos[i];
            plataformaActual = nullptr;
            return;
        }
    }
}

void NivelEmbalse::revisarPiezas()
{
    for (int i = 0; i < piezas.size(); i++) {
        if (jimmy->chocaCon(*piezas[i])) {
            jimmy->recogerPieza(MASA_PIEZA);
            piezas[i]->setActiva(false);
            cargadas.append(piezas[i]);
        }
    }
}

void NivelEmbalse::revisarGallinazos()
{
    for (int i = 0; i < gallinazos.size(); i++) {
        gallinazos[i]->buscar(*jimmy);

        if (jimmy->esInmune() || !jimmy->chocaCon(*gallinazos[i])) {
            continue;
        }
        // el golpe le tumba la ultima pieza que recogio y vuelve a su sitio
        if (!cargadas.isEmpty()) {
            Entidad *perdida = cargadas.takeLast();
            jimmy->soltarPieza(MASA_PIEZA);
            perdida->setActiva(true);
        }
        // si estaba colgado tambien lo suelta
        if (ganchoActual != nullptr) {
            jimmy->soltarse(Vector2D(0, 0));
            ganchoActual = nullptr;
            tiempoSinGancho = 0;
        }
        jimmy->volverInmune(TIEMPO_INMUNE);
    }
}

void NivelEmbalse::revisarAgua()
{
    float pies = jimmy->getY() + jimmy->getAlto();
    if (pies > yAgua + PROFUNDIDAD_MAXIMA) {
        caerAlAgua();
    }
}

void NivelEmbalse::revisarEntrega()
{
    if (!jimmy->estaEnSuelo() || jimmy->getPiezas() == 0) {
        return;
    }
    float centro = jimmy->getX() + jimmy->getAncho() / 2;
    if (centro > X_CASA && centro < X_CASA + ANCHO_CASA) {
        piezasEntregadas += jimmy->entregarPiezas();
        cargadas.clear();
        if (piezasEntregadas == piezas.size()) {
            estado = GANADO;
        }
    }
}

void NivelEmbalse::caerAlAgua()
{
    caidas++;
    plataformaActual = nullptr;
    ganchoActual = nullptr;
    jimmy->perderVida();
    if (jimmy->getVidas() == 0) {
        estado = PERDIDO;
        return;
    }
    jimmy->reaparecer(puntoSeguro.x, puntoSeguro.y);
    jimmy->volverInmune(TIEMPO_INMUNE);
}

const QVector<Gancho *> &NivelEmbalse::getGanchos() const
{
    return ganchos;
}

const QVector<Entidad *> &NivelEmbalse::getPiezas() const
{
    return piezas;
}

float NivelEmbalse::getYAgua() const
{
    return yAgua;
}

float NivelEmbalse::getXCasa() const
{
    return X_CASA;
}

float NivelEmbalse::getAnchoCasa() const
{
    return ANCHO_CASA;
}

int NivelEmbalse::getPiezasEntregadas() const
{
    return piezasEntregadas;
}

int NivelEmbalse::getPiezasTotales() const
{
    return piezas.size();
}

int NivelEmbalse::getCaidas() const
{
    return caidas;
}
