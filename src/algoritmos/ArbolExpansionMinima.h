// ArbolExpansionMinima.h - arbol de expansion minima (MST) con Kruskal.
//
// El MST es el conjunto de aristas que conecta todos los vertices con el
// menor costo total y sin formar ciclos. En el proyecto representa el
// tendido "minimo" de cables o tuberias para cubrir todo el campus.
//
// Kruskal:
//   1. Ordena las aristas de la mas barata a la mas cara.
//   2. Las recorre en ese orden y toma cada una solo si une dos partes que
//      todavia no estaban conectadas (lo revisa con Union-Find).
// Costo: O(E log E), por el ordenamiento.
//
// Se calcula sobre el grafo sin direccion y sin las aristas cerradas. Si la
// red no es conexa el resultado es un bosque (un arbol por componente).

#ifndef ARBOLEXPANSIONMINIMA_H
#define ARBOLEXPANSIONMINIMA_H

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class ArbolExpansionMinima {
public:
    // Calcula el MST segun el criterio (distancia o tiempo). Ademas del
    // costo, compara contra el costo de toda la red para dar el % de ahorro.
    ResultadoMST calcularKruskal(const Grafo& pGrafo, CriterioPeso pCriterio) const;
};

#endif
