// ============================================================
// UnionFind.cpp  -  implementacion de Union-Find
// ============================================================

#include "algoritmos/UnionFind.h"

UnionFind::UnionFind(int pCantidad) : padre(pCantidad), rango(pCantidad, 0), cantidadConjuntos(pCantidad) {
    // Al inicio cada elemento es su propio conjunto
    for (int i = 0; i < pCantidad; i++) {
        padre[i] = i;
    }
}

int UnionFind::encontrar(int pElemento) {
    // Compresion de caminos. Todos los del camino quedan apuntando directo a la raiz
    if (padre[pElemento] != pElemento) {
        padre[pElemento] = encontrar(padre[pElemento]);
    }
    return padre[pElemento];
}

bool UnionFind::unir(int pA, int pB) {
    int raizA = encontrar(pA);
    int raizB = encontrar(pB);
    if (raizA == raizB) {
        return false;  // ya estaban en el mismo conjunto
    }

    // Union por rango. El arbol mas bajo se cuelga del mas alto para que no crezca
    if (rango[raizA] < rango[raizB]) {
        padre[raizA] = raizB;
    } else if (rango[raizA] > rango[raizB]) {
        padre[raizB] = raizA;
    } else {
        padre[raizB] = raizA;
        rango[raizA]++;
    }
    cantidadConjuntos--;
    return true;
}
