// RuteoDijkstra.h - ruta optima de un origen a un destino con Dijkstra.
//
// Idea del algoritmo: siempre se expande el vertice mas cercano al origen
// que todavia no se ha visitado. Como todos los pesos son positivos, cuando
// un vertice sale de la cola su distancia ya es la menor posible.
// Se usa una cola de prioridad (priority_queue) para sacar ese vertice
// rapido, en O((V + E) log V).

#ifndef RUTEODIJKSTRA_H
#define RUTEODIJKSTRA_H

#include "algoritmos/EstrategiaRuteo.h"

class RuteoDijkstra : public EstrategiaRuteo {
public:
    // Ver EstrategiaRuteo::calcularRuta. Ademas cuenta cuantos vertices
    // exploro, para compararlo con A*.
    ResultadoRuta calcularRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                               CriterioPeso pCriterio) const override;
    std::string getNombre() const override { return "Dijkstra"; }
};

#endif
