// ============================================================
// AnalizadorCriticos.cpp  -  implementacion de Tarjan
// ============================================================

#include "algoritmos/AnalizadorCriticos.h"

#include <algorithm>

ResultadoCriticos AnalizadorCriticos::analizar(const Grafo& pGrafo) {
    int cantidad = pGrafo.getCantidadVertices();
    descubrimiento.assign(cantidad, -1);
    bajo.assign(cantidad, 0);
    tamanoSubarbol.assign(cantidad, 0);
    esArticulacion.assign(cantidad, false);
    puentes.clear();
    tiempo = 0;

    for (int v = 0; v < cantidad; v++) {
        if (descubrimiento[v] != -1) {
            continue;
        }
        // Cada vertice sin visitar es la raiz de una componente nueva
        size_t primerPuente = puentes.size();
        dfsTarjan(pGrafo, v, -1);

        // Ya se conoce el tamano de la componente, asi que se puede saber
        // cuantos vertices quedan del otro lado de cada puente encontrado en ella
        int tamanoComponente = tamanoSubarbol[v];
        for (size_t i = primerPuente; i < puentes.size(); i++) {
            int ladoHijo = puentes[i].tamanoMenor;  // aqui se guardo el subarbol del hijo
            int otroLado = tamanoComponente - ladoHijo;
            puentes[i].tamanoMenor = std::min(ladoHijo, otroLado);
            puentes[i].tamanoMayor = std::max(ladoHijo, otroLado);
        }
    }

    ResultadoCriticos resultado;
    for (int v = 0; v < cantidad; v++) {
        if (esArticulacion[v]) {
            resultado.articulaciones.push_back(v);
        }
    }
    resultado.puentes = puentes;
    return resultado;
}

void AnalizadorCriticos::dfsTarjan(const Grafo& pGrafo, int pVertice, int pAristaPadre) {
    descubrimiento[pVertice] = tiempo;
    bajo[pVertice] = tiempo;
    tiempo++;
    tamanoSubarbol[pVertice] = 1;
    int hijos = 0;

    for (int indiceArista : pGrafo.getAristasIncidentes(pVertice)) {
        // No se vuelve por la misma arista por la que se llego
        if (indiceArista == pAristaPadre) {
            continue;
        }
        int vecino = pGrafo.getArista(indiceArista).getOtroExtremo(pVertice);

        if (descubrimiento[vecino] == -1) {
            // Arista de arbol, se baja al vecino
            hijos++;
            dfsTarjan(pGrafo, vecino, indiceArista);
            tamanoSubarbol[pVertice] += tamanoSubarbol[vecino];
            bajo[pVertice] = std::min(bajo[pVertice], bajo[vecino]);

            // Si el subarbol del vecino no tiene ningun camino de regreso por encima
            // de pVertice, la arista es la unica conexion. Es un puente
            if (bajo[vecino] > descubrimiento[pVertice]) {
                InfoPuente puente;
                puente.arista = indiceArista;
                puente.tamanoMenor = tamanoSubarbol[vecino];  // se ajusta al final en analizar
                puentes.push_back(puente);
            }

            // Si el subarbol del vecino no puede llegar mas arriba que pVertice,
            // quitar pVertice lo separa. La raiz se revisa aparte
            if (pAristaPadre != -1 && bajo[vecino] >= descubrimiento[pVertice]) {
                esArticulacion[pVertice] = true;
            }
        } else {
            // Arista de retroceso hacia un ancestro, da un camino alternativo hacia arriba
            bajo[pVertice] = std::min(bajo[pVertice], descubrimiento[vecino]);
        }
    }

    // La raiz del DFS es articulacion solo si tiene dos o mas hijos en el arbol
    if (pAristaPadre == -1 && hijos > 1) {
        esArticulacion[pVertice] = true;
    }
}
