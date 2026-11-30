// SimuladorCierres.h - simula el cierre de una o varias aristas (por
// mantenimiento o por un incidente) y mide el efecto sobre una ruta.
//
// Pasos:
//   1. Calcula la ruta original.
//   2. Cierra las aristas pedidas. Las que no son cerrables (can_close =
//      false) no se cierran y se avisa en el mensaje.
//   3. Recalcula la ruta con los cierres aplicados.
//   4. Reporta el desvio: cuanto cambian el costo, la longitud y el tiempo.
//
// Usa la estrategia de ruteo que reciba (Dijkstra o A*) sin saber cual es.
// A diferencia de la ruta alternativa, aqui los cierres SI quedan aplicados
// para verlos en el mapa; se deshacen con Grafo::abrirTodas.

#ifndef SIMULADORCIERRES_H
#define SIMULADORCIERRES_H

#include <string>
#include <vector>

#include "algoritmos/EstrategiaRuteo.h"
#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class SimuladorCierres {
public:
    // Calcula la ruta, cierra pAristas, la recalcula y compara las dos.
    // Los cierres quedan aplicados para verlos en el mapa y se revierten con Grafo::abrirTodas.
    // Las aristas que no son cerrables no se cierran y se avisan en pMensaje
    ResultadoDesvio simular(Grafo& pGrafo, const EstrategiaRuteo& pEstrategia, int pOrigen,
                            int pDestino, CriterioPeso pCriterio,
                            const std::vector<int>& pAristas, std::string& pMensaje) const;
};

#endif
