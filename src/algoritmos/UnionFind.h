// UnionFind.h - estructura de conjuntos disjuntos (Union-Find).
//
// Mantiene varios grupos de elementos que no se repiten entre si. Sirve para
// preguntar rapido "estan estos dos vertices ya conectados?", que es lo que
// necesita Kruskal para no formar ciclos.
//
// Cada conjunto es un arbol y su raiz es el representante. Dos mejoras hacen
// que las operaciones cuesten casi O(1):
//   - compresion de caminos: al buscar la raiz, todos los nodos del camino
//     quedan apuntando directo a ella;
//   - union por rango: al unir, el arbol mas bajo se cuelga del mas alto.

#ifndef UNIONFIND_H
#define UNIONFIND_H

#include <vector>

class UnionFind {
public:
    // Crea pCantidad conjuntos, uno por elemento (0 .. pCantidad-1).
    explicit UnionFind(int pCantidad);

    // Representante del conjunto donde esta pElemento
    int encontrar(int pElemento);

    // Une los conjuntos de pA y pB. Devuelve false si ya estaban juntos
    bool unir(int pA, int pB);

    // Cuantos conjuntos quedan. Al final de Kruskal, mas de 1 significa que
    // la red no es conexa.
    int getCantidadConjuntos() const { return cantidadConjuntos; }

private:
    std::vector<int> padre;   // padre de cada elemento; la raiz es su propio padre
    std::vector<int> rango;   // cota de la altura de cada arbol
    int cantidadConjuntos = 0;
};

#endif
