// ============================================================
// SimuladorCierres.cpp  -  simulacion de cierres y calculo del desvio
// ============================================================

#include "servicios/SimuladorCierres.h"

ResultadoDesvio SimuladorCierres::simular(Grafo& pGrafo, const EstrategiaRuteo& pEstrategia,
                                          int pOrigen, int pDestino, CriterioPeso pCriterio,
                                          const std::vector<int>& pAristas,
                                          std::string& pMensaje) const {
    ResultadoDesvio resultado;
    pMensaje.clear();

    // Ruta antes de los cierres nuevos
    resultado.original = pEstrategia.calcularRuta(pGrafo, pOrigen, pDestino, pCriterio);

    // Se cierra cada arista marcada. cerrarArista se niega con las no cerrables.
    for (int indice : pAristas) {
        const Arista& arista = pGrafo.getArista(indice);
        std::string nombre = pGrafo.getVertice(arista.getOrigen()).getId() + " - " +
                             pGrafo.getVertice(arista.getDestino()).getId();
        if (pGrafo.cerrarArista(indice)) {
            resultado.aristasCerradas.push_back(indice);
        } else {
            pMensaje += "La arista " + nombre + " no se puede cerrar (can_close = false).\n";
        }
    }

    // Ruta con los cierres aplicados
    resultado.nueva = pEstrategia.calcularRuta(pGrafo, pOrigen, pDestino, pCriterio);

    // Los deltas solo tienen sentido si existen las dos rutas
    if (resultado.original.encontrada && resultado.nueva.encontrada) {
        resultado.deltaCosto = resultado.nueva.costo - resultado.original.costo;
        resultado.deltaLongitud = resultado.nueva.longitudTotal - resultado.original.longitudTotal;
        resultado.deltaTiempo = resultado.nueva.tiempoTotal - resultado.original.tiempoTotal;
    } else if (resultado.original.encontrada) {
        pMensaje += "Con estos cierres el destino queda inalcanzable.\n";
    }
    return resultado;
}
