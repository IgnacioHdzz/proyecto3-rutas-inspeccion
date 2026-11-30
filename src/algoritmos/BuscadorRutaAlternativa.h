// BuscadorRutaAlternativa.h - ruta alternativa simple.
//
// Pasos:
//   1. Calcula la ruta principal con la estrategia elegida (Dijkstra o A*).
//   2. Elige la arista mas "critica" de esa ruta (por peso o por puente).
//   3. Si esa arista es un puente, no existe alternativa: quitarla parte
//      la red en dos.
//   4. Si no, la deshabilita, recalcula la ruta y la vuelve a habilitar.
//
// La arista se quita solo mientras se recalcula y despues queda como
// estaba. No se usa cerrarArista porque aqui no es un cierre real sino una
// simulacion de "que pasa si esta falla", y tiene que funcionar aunque la
// arista no sea cerrable.

#ifndef BUSCADORRUTAALTERNATIVA_H
#define BUSCADORRUTAALTERNATIVA_H

#include "algoritmos/EstrategiaRuteo.h"
#include "algoritmos/Resultados.h"
#include "modelo/Grafo.h"

// Como se elige la arista mas critica de la ruta principal:
//   - POR_PESO: la de mayor peso (la mas lenta o la mas larga).
//   - POR_PUENTE: el primer puente de la ruta. Si la ruta no tiene puentes,
//     se usa POR_PESO.
enum class CriterioCritico { POR_PESO, POR_PUENTE };

class BuscadorRutaAlternativa {
public:
    // Devuelve la ruta principal, la arista que se evito y la ruta alternativa.
    // pCriticos trae los puentes calculados con Tarjan. pGrafo se modifica
    // durante el calculo, pero al terminar queda igual que antes.
    ResultadoAlternativa buscar(Grafo& pGrafo, const EstrategiaRuteo& pEstrategia,
                                int pOrigen, int pDestino, CriterioPeso pCriterio,
                                CriterioCritico pCriterioCritico,
                                const ResultadoCriticos& pCriticos) const;

private:
    // La arista de la ruta con mayor peso. Si hay empate, la primera.
    int elegirPorPeso(const Grafo& pGrafo, const ResultadoRuta& pRuta,
                      CriterioPeso pCriterio) const;

    // El primer puente que aparece en la ruta, o -1 si no pasa por ninguno.
    int elegirPorPuente(const ResultadoRuta& pRuta, const ResultadoCriticos& pCriticos) const;

    // true si la arista esta en la lista de puentes.
    bool esPuente(int pArista, const ResultadoCriticos& pCriticos) const;
};

#endif
