// Resultados.h - estructuras que devuelven los algoritmos.
//
// Solo transportan datos entre la logica y la interfaz: los algoritmos las
// llenan, los reportes las convierten en texto y los paneles las usan para
// resaltar en el mapa. Vertices y aristas se guardan por indice dentro del
// Grafo, no por id de texto.

#ifndef RESULTADOS_H
#define RESULTADOS_H

#include <string>
#include <vector>

// Resultado de Dijkstra o A*. Si no hay ruta, encontrada queda en false
// y las listas vacias.
struct ResultadoRuta {
    bool encontrada = false;
    std::vector<int> vertices;   // secuencia de origen a destino
    std::vector<int> aristas;    // aristas usadas, en el mismo orden
    double costo = 0.0;          // segun el criterio con que se calculo
    double longitudTotal = 0.0;
    double tiempoTotal = 0.0;
    int nodosExplorados = 0;     // para comparar Dijkstra contra A*
    std::string algoritmo;
};

// Componentes conexas: cada una es la lista de vertices que la forman.
struct ResultadoComponentes {
    std::vector<std::vector<int>> componentes;  // cada una es una lista de vertices
};

// Un puente y el tamano de las dos partes en que queda dividida la red
// si se quita. Se usa para ordenar los puentes por que tan criticos son.
struct InfoPuente {
    int arista = -1;
    int tamanoMenor = 0;   // vertices del lado mas pequeno al quitar el puente
    int tamanoMayor = 0;
};

// Resultado de Tarjan: puntos de articulacion (vertices) y puentes (aristas).
struct ResultadoCriticos {
    std::vector<int> articulaciones;
    std::vector<InfoPuente> puentes;
};

// Arbol de expansion minima: sus aristas, su costo y el ahorro contra la red completa.
struct ResultadoMST {
    std::vector<int> aristas;
    double costoTotal = 0.0;
    double costoRed = 0.0;          // costo de toda la red habilitada
    double porcentajeAhorro = 0.0;
    int cantidadComponentes = 1;    // mayor que 1 significa que es un bosque
};

// Ruta alternativa: la principal, la arista que se evito y la nueva ruta.
struct ResultadoAlternativa {
    ResultadoRuta principal;
    ResultadoRuta alternativa;
    int aristaEvitada = -1;
    bool aristaEraPuente = false;   // si es true no existe alternativa posible
};

// Simulacion de cierres: la ruta antes y despues de cerrar, y cuanto cambio
// el costo, la longitud y el tiempo (nueva - original).
struct ResultadoDesvio {
    ResultadoRuta original;
    ResultadoRuta nueva;
    std::vector<int> aristasCerradas;
    double deltaCosto = 0.0;
    double deltaLongitud = 0.0;
    double deltaTiempo = 0.0;
};

#endif
