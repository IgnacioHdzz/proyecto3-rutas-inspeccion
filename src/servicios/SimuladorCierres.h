#ifndef SIMULADORCIERRES_H
#define SIMULADORCIERRES_H

#include <string>
#include <vector>

#include "algoritmos/EstrategiaRuteo.h"
#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

// Cierra aristas y mide el efecto sobre una ruta (delta de costo, longitud y tiempo).
// Usa la estrategia de ruteo que reciba, sin saber si es Dijkstra o A*.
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
