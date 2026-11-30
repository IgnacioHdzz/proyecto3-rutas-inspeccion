// AnalizadorCriticos.h - algoritmo de Tarjan para encontrar puentes y
// puntos de articulacion.
//
//   - Puente: arista que, si se quita, divide la red en dos partes.
//   - Punto de articulacion: vertice que, si se quita, divide la red.
//
// Idea: se hace un DFS y a cada vertice se le anota:
//   - descubrimiento: en que momento se visito;
//   - bajo: el descubrimiento mas antiguo al que se puede volver desde su
//     subarbol usando aristas que no son del arbol del DFS.
// Si el subarbol de un vecino no puede volver por encima del vertice, la
// arista entre ellos es un puente. Todo se resuelve en un solo recorrido,
// O(V + E).
//
// En el mismo DFS se calcula el tamano del subarbol de cada vertice. Con eso
// se sabe cuantos vertices quedan a cada lado de cada puente, sin tener que
// hacer un recorrido aparte por cada uno.
//
// Trabaja sobre el grafo sin direccion: los puentes y articulaciones se
// definen para la conexion fisica, sin importar el sentido de las calles.

#ifndef ANALIZADORCRITICOS_H
#define ANALIZADORCRITICOS_H

#include <vector>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class AnalizadorCriticos {
public:
    // Encuentra todos los puentes y puntos de articulacion de la red.
    // Si la red tiene varias componentes, revisa cada una.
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
