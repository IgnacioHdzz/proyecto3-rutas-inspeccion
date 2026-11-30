#ifndef ANALIZADORCRITICOS_H
#define ANALIZADORCRITICOS_H

#include <vector>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

// Algoritmo de Tarjan para puentes y puntos de articulacion.
// Trabaja sobre el grafo sin direccion. En el mismo DFS calcula el tamano
// del subarbol de cada vertice, y con eso cuantos vertices quedan a cada
// lado de cada puente (D7).
class AnalizadorCriticos {
public:
    ResultadoCriticos analizar(const Grafo& pGrafo);

private:
    // pAristaPadre es la arista por la que se llego a pVertice. Se usa la arista
    // y no el vertice padre para manejar bien dos aristas entre el mismo par
    void dfsTarjan(const Grafo& pGrafo, int pVertice, int pAristaPadre);

    std::vector<int> descubrimiento;  // momento en que se visito cada vertice, -1 si no
    std::vector<int> bajo;            // descubrimiento mas bajo alcanzable desde el subarbol
    std::vector<int> tamanoSubarbol;
    std::vector<bool> esArticulacion;
    std::vector<InfoPuente> puentes;
    int tiempo = 0;
};

#endif
