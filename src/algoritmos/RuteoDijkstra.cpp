// ============================================================
// RuteoDijkstra.cpp  -  implementacion de Dijkstra
// ============================================================

#include "algoritmos/RuteoDijkstra.h"

#include <functional>
#include <limits>
#include <queue>
#include <utility>

ResultadoRuta RuteoDijkstra::calcularRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                                          CriterioPeso pCriterio) const {
    // Si el origen o el destino no existen se devuelve un resultado vacio.
    const int cantidad = pGrafo.getCantidadVertices();
    if (pOrigen < 0 || pOrigen >= cantidad || pDestino < 0 || pDestino >= cantidad) {
        ResultadoRuta vacio;
        vacio.algoritmo = getNombre();
        return vacio;
    }

    const double INFINITO = std::numeric_limits<double>::infinity();
    // distancia[v]: mejor costo conocido desde el origen hasta v.
    // aristaPrevia[v]: arista por la que se llego a v con ese costo.
    // visitado[v]: true cuando la distancia de v ya es definitiva.
    std::vector<double> distancia(cantidad, INFINITO);
    std::vector<int> aristaPrevia(cantidad, -1);
    std::vector<bool> visitado(cantidad, false);

    // Cola de prioridad de minimos con pares (distancia, vertice):
    // siempre sale primero el vertice mas cercano al origen.
    using Par = std::pair<double, int>;
    std::priority_queue<Par, std::vector<Par>, std::greater<Par>> cola;

    distancia[pOrigen] = 0.0;
    cola.push({0.0, pOrigen});
    int nodosExplorados = 0;

    while (!cola.empty()) {
        int actual = cola.top().second;
        cola.pop();

        // Un mismo vertice puede estar varias veces en la cola, con distancias
        // viejas. Solo cuenta la primera vez que sale, que es la menor.
        if (visitado[actual]) {
            continue;
        }
        visitado[actual] = true;
        nodosExplorados++;

        // Al sacar el destino su distancia ya es definitiva, no hace falta seguir.
        if (actual == pDestino) {
            break;
        }

        // Se revisa cada vecino al que se puede ir. getAristasSalientes ya se
        // salta las cerradas y respeta las de un solo sentido.
        // Si pasando por "actual" se llega mas barato al vecino, se actualiza.
        for (int indiceArista : pGrafo.getAristasSalientes(actual)) {
            const Arista& arista = pGrafo.getArista(indiceArista);
            int vecino = arista.getOtroExtremo(actual);
            double nuevaDistancia = distancia[actual] + arista.getPeso(pCriterio);
            if (nuevaDistancia < distancia[vecino]) {
                distancia[vecino] = nuevaDistancia;
                aristaPrevia[vecino] = indiceArista;
                cola.push({nuevaDistancia, vecino});
            }
        }
    }

    ResultadoRuta resultado = reconstruirRuta(pGrafo, pOrigen, pDestino, aristaPrevia, pCriterio);
    resultado.nodosExplorados = nodosExplorados;
    return resultado;
}
