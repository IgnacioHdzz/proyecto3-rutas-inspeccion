// EstrategiaRuteo.h - interfaz comun de los algoritmos de ruteo.
//
// Se usa el patron Strategy: Dijkstra y A* heredan de esta clase e
// implementan calcularRuta, cada uno a su manera. El resto del programa
// (SistemaRed, la ruta alternativa y la simulacion de cierres) solo conoce
// esta interfaz, asi que funciona con cualquiera de los dos algoritmos y se
// puede cambiar de uno a otro sin tocar nada mas.
//
// Tambien tiene reconstruirRuta, que comparten los dos algoritmos para
// armar el resultado final.

#ifndef ESTRATEGIARUTEO_H
#define ESTRATEGIARUTEO_H

#include <string>
#include <vector>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class EstrategiaRuteo {
public:
    virtual ~EstrategiaRuteo() = default;

    // Calcula la mejor ruta de pOrigen a pDestino segun el criterio (tiempo o
    // distancia). Respeta las calles de un solo sentido y no usa aristas cerradas.
    // Si no hay ruta devuelve un resultado con encontrada = false.
    virtual ResultadoRuta calcularRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                                       CriterioPeso pCriterio) const = 0;

    // Nombre del algoritmo para mostrarlo en los reportes.
    virtual std::string getNombre() const = 0;

protected:
    // Arma el ResultadoRuta a partir de pAristaPrevia, donde cada algoritmo
    // fue guardando por cual arista llego a cada vertice. Recorre esas aristas
    // desde el destino hacia atras y suma el costo, la longitud y el tiempo.
    ResultadoRuta reconstruirRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                                  const std::vector<int>& pAristaPrevia,
                                  CriterioPeso pCriterio) const;
};

#endif
