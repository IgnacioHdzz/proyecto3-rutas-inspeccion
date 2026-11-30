// ============================================================
// EstrategiaRuteo.cpp  -  reconstruccion de la ruta (comun a Dijkstra y A*)
// ============================================================

#include "algoritmos/EstrategiaRuteo.h"

#include <algorithm>

ResultadoRuta EstrategiaRuteo::reconstruirRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                                               const std::vector<int>& pAristaPrevia,
                                               CriterioPeso pCriterio) const {
    ResultadoRuta resultado;
    resultado.algoritmo = getNombre();

    // Si al destino no se llego por ninguna arista, no hay ruta. La excepcion
    // es cuando origen y destino son el mismo vertice: la ruta es solo ese vertice.
    if (pOrigen != pDestino && pAristaPrevia[pDestino] < 0) {
        return resultado;
    }

    // Se camina del destino hacia el origen: en cada vertice se toma la arista
    // por la que se llego, se cruza al otro extremo y se suman sus valores.
    int actual = pDestino;
    resultado.vertices.push_back(actual);
    while (actual != pOrigen) {
        int indiceArista = pAristaPrevia[actual];
        const Arista& arista = pGrafo.getArista(indiceArista);
        resultado.aristas.push_back(indiceArista);
        resultado.costo += arista.getPeso(pCriterio);
        resultado.longitudTotal += arista.getLongitud();
        resultado.tiempoTotal += arista.getTiempo();
        actual = arista.getOtroExtremo(actual);
        resultado.vertices.push_back(actual);
    }

    // La ruta quedo al reves (de destino a origen), asi que se invierte.
    std::reverse(resultado.vertices.begin(), resultado.vertices.end());
    std::reverse(resultado.aristas.begin(), resultado.aristas.end());
    resultado.encontrada = true;
    return resultado;
}
