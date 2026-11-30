// ReportesRed.h - top-k de elementos criticos y texto de los reportes de la
// red: recorridos, componentes, puentes y articulaciones, MST y cierres.
//
// Solo trabaja con resultados ya calculados; no ejecuta ningun algoritmo.
// El texto se arma con columnas alineadas para verse en la fuente de ancho
// fijo del area de reportes.

#ifndef REPORTESRED_H
#define REPORTESRED_H

#include <string>
#include <utility>
#include <vector>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class ReportesRed {
public:
    // Los k puntos de articulacion mas criticos: ordenados por grado de mayor
    // a menor, porque un vertice con mas conexiones afecta a mas tramos.
    // Devuelve pares (vertice, grado).
    std::vector<std::pair<int, int>> topVerticesCriticos(const Grafo& pGrafo,
                                                         const ResultadoCriticos& pCriticos,
                                                         int pK) const;

    // Los k puentes mas criticos: ordenados por el tamano de la parte que
    // queda aislada al quitarlos (tamanoMenor), de mayor a menor.
    std::vector<InfoPuente> topPuentesCriticos(const ResultadoCriticos& pCriticos, int pK) const;

    // Textos de cada reporte, listos para mostrar.
    std::string textoRecorrido(const Grafo& pGrafo, const std::vector<int>& pOrden) const;
    std::string textoComponentes(const Grafo& pGrafo,
                                 const ResultadoComponentes& pComponentes) const;
    std::string textoCriticos(const Grafo& pGrafo, const ResultadoCriticos& pCriticos) const;
    std::string textoTopVertices(const Grafo& pGrafo,
                                 const std::vector<std::pair<int, int>>& pTop) const;
    std::string textoTopPuentes(const Grafo& pGrafo, const std::vector<InfoPuente>& pTop) const;

    // Costo, lista de aristas y porcentaje de ahorro contra la red completa
    std::string textoMST(const Grafo& pGrafo, const ResultadoMST& pMST) const;

    // Ruta antes y despues del cierre con los deltas
    std::string textoDesvio(const Grafo& pGrafo, const ResultadoDesvio& pDesvio) const;
};

#endif
