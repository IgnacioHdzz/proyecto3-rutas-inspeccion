// RuteoAEstrella.h - ruta optima con A* (A estrella).
//
// Es como Dijkstra, pero la cola no ordena solo por lo que ya se recorrio,
// sino por lo recorrido + una estimacion de lo que falta (la heuristica).
// Asi explora primero en direccion al destino y normalmente visita menos
// vertices que Dijkstra.
//
// Heuristica: distancia en linea recta entre las coordenadas x, y.
// Problema: las coordenadas del CSV no estan en la misma unidad que length.
// Solucion: se multiplica por un factor de escala, el menor
// length / distanciaEuclidiana de todas las aristas. Con ese factor la
// estimacion nunca es mayor que el costo real (la heuristica es "admisible"),
// y por eso A* sigue dando la ruta optima, la misma que Dijkstra.
// Con el criterio tiempo se divide ademas entre la velocidad maxima de la
// red, porque ningun tramo se puede recorrer mas rapido que eso.

#ifndef RUTEOAESTRELLA_H
#define RUTEOAESTRELLA_H

#include "algoritmos/EstrategiaRuteo.h"

class RuteoAEstrella : public EstrategiaRuteo {
public:
    // Ver EstrategiaRuteo::calcularRuta. Tambien cuenta los vertices explorados.
    ResultadoRuta calcularRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                               CriterioPeso pCriterio) const override;
    std::string getNombre() const override { return "A*"; }

private:
    // Estimacion del costo que falta para ir de pDesde a pHasta.
    double heuristica(const Grafo& pGrafo, int pDesde, int pHasta, CriterioPeso pCriterio,
                      double pFactorEscala, double pVelocidadMaxima) const;

    // Distancia en linea recta entre dos vertices usando sus coordenadas.
    double distanciaEuclidiana(const Vertice& pA, const Vertice& pB) const;

    // El menor length / distanciaEuclidiana entre todas las aristas.
    // Devuelve 0 si no hay aristas con longitud en linea recta mayor que 0.
    double calcularFactorEscala(const Grafo& pGrafo) const;

    // La mayor velocidad (speed_limit) de toda la red.
    double calcularVelocidadMaxima(const Grafo& pGrafo) const;
};

#endif
