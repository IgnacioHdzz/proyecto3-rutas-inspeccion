// ReportesRuteo.h - arma el texto de los resultados de ruteo que se
// muestran en la parte de abajo de la ventana.
//
// Solo da formato a resultados que ya se calcularon; no ejecuta ningun
// algoritmo. Asi la logica de los calculos y la forma de mostrarlos quedan
// separadas.

#ifndef REPORTESRUTEO_H
#define REPORTESRUTEO_H

#include <string>

#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

class ReportesRuteo {
public:
    // Reporte de una ruta: la secuencia de nodos, una tabla con la longitud y
    // el tiempo de cada tramo, los totales, el costo segun el criterio y
    // cuantos vertices exploro el algoritmo. Ejemplo:
    //   Ruta: A -> C -> D
    //   Tramo        Longitud      Tiempo
    //   A -> C         360.00       14.40
    //   ...
    std::string textoRuta(const Grafo& pGrafo, const ResultadoRuta& pRuta) const;

    // Reporte de la ruta alternativa: la ruta principal, la arista que se
    // evito y la ruta alternativa con la diferencia de longitud y tiempo.
    // Si no hay alternativa explica por que (era un puente, no queda otra
    // ruta, o el origen y el destino son el mismo).
    std::string textoAlternativa(const Grafo& pGrafo,
                                 const ResultadoAlternativa& pAlternativa) const;
};

#endif
