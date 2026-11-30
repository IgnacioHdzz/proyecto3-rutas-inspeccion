// ============================================================
// ArbolExpansionMinima.cpp  -  implementacion de Kruskal
// ============================================================

#include "algoritmos/ArbolExpansionMinima.h"

#include <algorithm>
#include <vector>

#include "algoritmos/UnionFind.h"

ResultadoMST ArbolExpansionMinima::calcularKruskal(const Grafo& pGrafo,
                                                   CriterioPeso pCriterio) const {
    ResultadoMST resultado;

    // Solo cuentan las aristas habilitadas. La direccion no importa para el tendido
    std::vector<int> candidatas;
    for (int i = 0; i < pGrafo.getCantidadAristas(); i++) {
        if (pGrafo.getArista(i).estaHabilitada()) {
            candidatas.push_back(i);
        }
    }

    // Kruskal, se recorren las aristas de la mas barata a la mas cara
    std::sort(candidatas.begin(), candidatas.end(), [&](int pA, int pB) {
        return pGrafo.getArista(pA).getPeso(pCriterio) < pGrafo.getArista(pB).getPeso(pCriterio);
    });

    UnionFind conjuntos(pGrafo.getCantidadVertices());
    for (int indice : candidatas) {
        const Arista& arista = pGrafo.getArista(indice);
        // Si sus extremos ya estaban conectados, tomarla formaria un ciclo
        if (conjuntos.unir(arista.getOrigen(), arista.getDestino())) {
            resultado.aristas.push_back(indice);
            resultado.costoTotal += arista.getPeso(pCriterio);
        }
    }

    resultado.costoRed = pGrafo.getCostoTotal(pCriterio);
    if (resultado.costoRed > 0) {
        resultado.porcentajeAhorro =
            100.0 * (resultado.costoRed - resultado.costoTotal) / resultado.costoRed;
    }
    // Mas de un conjunto al final significa que el grafo no es conexo y el resultado es un bosque
    resultado.cantidadComponentes = conjuntos.getCantidadConjuntos();
    return resultado;
}
