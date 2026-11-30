// ============================================================
// BuscadorRutaAlternativa.cpp  -  ruta alternativa evitando la arista critica
// ============================================================

#include "algoritmos/BuscadorRutaAlternativa.h"

ResultadoAlternativa BuscadorRutaAlternativa::buscar(Grafo& pGrafo,
                                                     const EstrategiaRuteo& pEstrategia,
                                                     int pOrigen, int pDestino,
                                                     CriterioPeso pCriterio,
                                                     CriterioCritico pCriterioCritico,
                                                     const ResultadoCriticos& pCriticos) const {
    ResultadoAlternativa resultado;
    resultado.principal = pEstrategia.calcularRuta(pGrafo, pOrigen, pDestino, pCriterio);
    resultado.alternativa.algoritmo = pEstrategia.getNombre();

    // Si no hay ruta principal, o el origen es igual al destino, no hay
    // ninguna arista que quitar.
    if (!resultado.principal.encontrada || resultado.principal.aristas.empty()) {
        return resultado;
    }

    // Se elige la arista mas critica. Si se pidio por puente y la ruta no
    // pasa por ningun puente, se usa la de mayor peso.
    int critica = -1;
    if (pCriterioCritico == CriterioCritico::POR_PUENTE) {
        critica = elegirPorPuente(resultado.principal, pCriticos);
    }
    if (critica < 0) {
        critica = elegirPorPeso(pGrafo, resultado.principal, pCriterio);
    }
    resultado.aristaEvitada = critica;

    // Un puente es la unica conexion entre dos partes de la red. Si se quita,
    // no hay otra forma de llegar, asi que ni siquiera se recalcula.
    if (esPuente(critica, pCriticos)) {
        resultado.aristaEraPuente = true;
        return resultado;
    }

    // Se quita la arista solo mientras se recalcula y despues se deja como
    // estaba. Se usa setHabilitada y no cerrarArista porque cerrarArista no deja
    // quitar aristas que no son cerrables, y aqui es solo una simulacion.
    Arista& arista = pGrafo.getArista(critica);
    bool estabaHabilitada = arista.estaHabilitada();
    arista.setHabilitada(false);
    resultado.alternativa = pEstrategia.calcularRuta(pGrafo, pOrigen, pDestino, pCriterio);
    arista.setHabilitada(estabaHabilitada);

    return resultado;
}

int BuscadorRutaAlternativa::elegirPorPeso(const Grafo& pGrafo, const ResultadoRuta& pRuta,
                                           CriterioPeso pCriterio) const {
    int mejor = -1;
    double mayorPeso = -1.0;
    for (int indiceArista : pRuta.aristas) {
        double peso = pGrafo.getArista(indiceArista).getPeso(pCriterio);
        if (peso > mayorPeso) {
            mayorPeso = peso;
            mejor = indiceArista;
        }
    }
    return mejor;
}

int BuscadorRutaAlternativa::elegirPorPuente(const ResultadoRuta& pRuta,
                                             const ResultadoCriticos& pCriticos) const {
    for (int indiceArista : pRuta.aristas) {
        if (esPuente(indiceArista, pCriticos)) {
            return indiceArista;
        }
    }
    return -1;
}

bool BuscadorRutaAlternativa::esPuente(int pArista, const ResultadoCriticos& pCriticos) const {
    for (const InfoPuente& puente : pCriticos.puentes) {
        if (puente.arista == pArista) {
            return true;
        }
    }
    return false;
}
