// Grafo.h - la red de infraestructura como grafo valorado.
//
// Representacion: lista de adyacencia con indices.
//   - vertices: vector con todos los vertices; el indice de cada uno es su
//     posicion en el vector.
//   - aristas: vector con todas las aristas. Cada arista se guarda UNA sola vez.
//   - adyacencia[v]: indices de las aristas que tocan al vertice v, sin
//     importar la direccion.
//   - indicePorId: traduce el id de texto ("A") a su indice (0).
//
// Se eligio sobre una matriz de adyacencia porque la matriz gasta V*V de
// memoria aunque la red tenga pocas conexiones, y sobre punteros porque con
// indices no hay memoria que liberar y cerrar una arista es cambiar una bandera.
//
// Las aristas de un solo sentido tambien se registran en los dos extremos.
// La direccion se decide al consultar:
//   - getAristasSalientes la respeta (para el ruteo y los cierres).
//   - getAristasIncidentes la ignora (para recorridos, Tarjan y MST), porque
//     una calle de un solo sentido igual une fisicamente los dos puntos.
//
// Aqui no van algoritmos, solo los datos y las consultas basicas.

#ifndef GRAFO_H
#define GRAFO_H

#include <string>
#include <unordered_map>
#include <vector>

#include "modelo/Arista.h"
#include "modelo/Vertice.h"

class Grafo {
public:
    Grafo() = default;

    // Agrega un vertice y devuelve el indice que le toco.
    // Si ya existe un vertice con el mismo id no lo agrega y devuelve -1.
    int agregarVertice(const Vertice& pVertice);

    // Agrega una arista y la registra en la adyacencia de sus dos extremos.
    // Devuelve el indice que le toco, o -1 si algun extremo no existe.
    int agregarArista(const Arista& pArista);

    int getCantidadVertices() const { return static_cast<int>(vertices.size()); }
    int getCantidadAristas() const { return static_cast<int>(aristas.size()); }
    const Vertice& getVertice(int pIndice) const { return vertices.at(pIndice); }
    const Arista& getArista(int pIndice) const { return aristas.at(pIndice); }
    Arista& getArista(int pIndice) { return aristas.at(pIndice); }

    // Traduce un id de texto ("A") a su indice. Devuelve -1 si no existe.
    int buscarIndice(const std::string& pId) const;

    // Aristas por las que se puede SALIR de pVertice: se salta las cerradas y,
    // si la arista es de un solo sentido, solo la devuelve desde su origen.
    // Las usan Dijkstra, A* y la simulacion de cierres.
    std::vector<int> getAristasSalientes(int pVertice) const;

    // Aristas que tocan a pVertice sin importar la direccion. Tambien se
    // salta las cerradas. Las usan los recorridos, Tarjan y el MST.
    std::vector<int> getAristasIncidentes(int pVertice) const;

    // Cantidad de aristas abiertas que tocan al vertice, sin importar la direccion.
    int getGrado(int pVertice) const;

    // Cierra una arista. Devuelve false si el indice no existe o si la arista
    // no es cerrable (can_close = false).
    bool cerrarArista(int pIndice);

    // Vuelve a abrir una arista o todas.
    void abrirArista(int pIndice);
    void abrirTodas();

    // Indices de las aristas que estan cerradas en este momento.
    std::vector<int> getAristasCerradas() const;

    // Suma del peso de todas las aristas abiertas. La usa el MST para
    // calcular el porcentaje de ahorro contra la red completa.
    double getCostoTotal(CriterioPeso pCriterio) const;

    // El grafo como texto (lista de adyacencia), para "imprimir el grafo".
    // Ejemplo de una linea: "A (Edificio A): B [long 400, vel 30], C [long 360, vel 25]"
    std::string toTexto() const;

private:
    std::vector<Vertice> vertices;
    std::vector<Arista> aristas;
    std::vector<std::vector<int>> adyacencia;          // indices de aristas por vertice
    std::unordered_map<std::string, int> indicePorId;  // id de texto -> indice
};

#endif
