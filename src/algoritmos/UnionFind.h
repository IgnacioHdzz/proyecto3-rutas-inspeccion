#ifndef UNIONFIND_H
#define UNIONFIND_H

#include <vector>

// Conjuntos disjuntos para Kruskal, con compresion de caminos y union por rango.
class UnionFind {
public:
    explicit UnionFind(int pCantidad);

    // Representante del conjunto donde esta pElemento
    int encontrar(int pElemento);

    // Une los conjuntos de pA y pB. Devuelve false si ya estaban juntos
    bool unir(int pA, int pB);

    int getCantidadConjuntos() const { return cantidadConjuntos; }

private:
    std::vector<int> padre;
    std::vector<int> rango;
    int cantidadConjuntos = 0;
};

#endif
