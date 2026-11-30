// Recorridos.h - recorridos en anchura (BFS) y en profundidad (DFS), y
// componentes conexas.
//
//   - BFS visita primero los vecinos directos, luego los vecinos de los
//     vecinos, etc. Usa una cola (std::queue).
//   - DFS avanza lo mas lejos posible por un camino antes de regresar.
//     Usa recursion, que funciona como una pila.
//
// Trabajan sobre el grafo SIN direccion (getAristasIncidentes): para saber
// que partes de la red estan conectadas fisicamente no importa el sentido
// de las calles. Las aristas cerradas no se usan.

#ifndef RECORRIDOS_H
#define RECORRIDOS_H

#include <vector>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class Recorridos {
public:
    // Orden en que se visitan los vertices partiendo de pOrigen.
    // Solo incluye los alcanzables; si el origen no existe devuelve una lista vacia.
    std::vector<int> bfs(const Grafo& pGrafo, int pOrigen) const;
    std::vector<int> dfs(const Grafo& pGrafo, int pOrigen) const;

    // Divide la red en componentes conexas usando BFS o DFS.
    // Los dos dan las mismas componentes; solo cambia el orden de los vertices.
    ResultadoComponentes componentesBFS(const Grafo& pGrafo) const;
    ResultadoComponentes componentesDFS(const Grafo& pGrafo) const;

    // true si la red es una sola componente. Se usa al cargar los datos
    // para avisar si hay partes aisladas.
    bool esConexo(const Grafo& pGrafo) const;

private:
    // Visita todo lo alcanzable desde pVertice y lo agrega a pOrden
    void bfsDesde(const Grafo& pGrafo, int pVertice, std::vector<bool>& pVisitados,
                  std::vector<int>& pOrden) const;
    void dfsDesde(const Grafo& pGrafo, int pVertice, std::vector<bool>& pVisitados,
                  std::vector<int>& pOrden) const;
};

#endif
