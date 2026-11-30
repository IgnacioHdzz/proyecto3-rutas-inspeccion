#ifndef ARBOLEXPANSIONMINIMA_H
#define ARBOLEXPANSIONMINIMA_H

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

// Arbol de expansion minima con Kruskal y UnionFind, sobre el grafo sin direccion.
// Si el grafo no es conexo el resultado es un bosque (cantidadComponentes > 1).
class ArbolExpansionMinima {
public:
    ResultadoMST calcularKruskal(const Grafo& pGrafo, CriterioPeso pCriterio) const;
};

#endif
