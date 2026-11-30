// ============================================================
// RuteoAEstrella.cpp  -  implementacion de A* y su heuristica
// ============================================================

#include "algoritmos/RuteoAEstrella.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

ResultadoRuta RuteoAEstrella::calcularRuta(const Grafo& pGrafo, int pOrigen, int pDestino,
                                           CriterioPeso pCriterio) const {
    // Si el origen o el destino no existen se devuelve un resultado vacio.
    const int cantidad = pGrafo.getCantidadVertices();
    if (pOrigen < 0 || pOrigen >= cantidad || pDestino < 0 || pDestino >= cantidad) {
        ResultadoRuta vacio;
        vacio.algoritmo = getNombre();
        return vacio;
    }

    // El factor y la velocidad maxima no cambian durante la busqueda,
    // asi que se calculan una sola vez.
    const double factorEscala = calcularFactorEscala(pGrafo);
    const double velocidadMaxima = calcularVelocidadMaxima(pGrafo);

    const double INFINITO = std::numeric_limits<double>::infinity();
    // costoReal[v]: lo que cuesta llegar del origen a v (sin la heuristica).
    std::vector<double> costoReal(cantidad, INFINITO);
    std::vector<int> aristaPrevia(cantidad, -1);
    std::vector<bool> visitado(cantidad, false);

    // Igual que en Dijkstra, pero la cola ordena por costo real + heuristica.
    using Par = std::pair<double, int>;
    std::priority_queue<Par, std::vector<Par>, std::greater<Par>> cola;

    costoReal[pOrigen] = 0.0;
    cola.push({heuristica(pGrafo, pOrigen, pDestino, pCriterio, factorEscala, velocidadMaxima),
               pOrigen});
    int nodosExplorados = 0;

    while (!cola.empty()) {
        int actual = cola.top().second;
        cola.pop();

        if (visitado[actual]) {
            continue;   // entrada vieja del mismo vertice
        }
        visitado[actual] = true;
        nodosExplorados++;

        if (actual == pDestino) {
            break;
        }

        for (int indiceArista : pGrafo.getAristasSalientes(actual)) {
            const Arista& arista = pGrafo.getArista(indiceArista);
            int vecino = arista.getOtroExtremo(actual);
            double nuevoCosto = costoReal[actual] + arista.getPeso(pCriterio);
            if (nuevoCosto < costoReal[vecino]) {
                costoReal[vecino] = nuevoCosto;
                aristaPrevia[vecino] = indiceArista;
                // En la cola se guarda lo recorrido + lo que se estima que falta.
                double estimado = nuevoCosto + heuristica(pGrafo, vecino, pDestino, pCriterio,
                                                          factorEscala, velocidadMaxima);
                cola.push({estimado, vecino});
            }
        }
    }

    ResultadoRuta resultado = reconstruirRuta(pGrafo, pOrigen, pDestino, aristaPrevia, pCriterio);
    resultado.nodosExplorados = nodosExplorados;
    return resultado;
}

double RuteoAEstrella::heuristica(const Grafo& pGrafo, int pDesde, int pHasta,
                                  CriterioPeso pCriterio, double pFactorEscala,
                                  double pVelocidadMaxima) const {
    // Linea recta entre los dos puntos, llevada a la unidad de length.
    double distancia = distanciaEuclidiana(pGrafo.getVertice(pDesde), pGrafo.getVertice(pHasta))
                       * pFactorEscala;
    // Para el tiempo: lo mas rapido posible seria ir en linea recta a la
    // velocidad maxima de la red. El tiempo real nunca puede ser menor.
    if (pCriterio == CriterioPeso::TIEMPO) {
        return distancia / pVelocidadMaxima;
    }
    return distancia;
}

double RuteoAEstrella::distanciaEuclidiana(const Vertice& pA, const Vertice& pB) const {
    double dx = pA.getX() - pB.getX();
    double dy = pA.getY() - pB.getY();
    return std::sqrt(dx * dx + dy * dy);
}

double RuteoAEstrella::calcularFactorEscala(const Grafo& pGrafo) const {
    // Se busca la arista con la menor relacion length / linea recta. Usando la
    // menor, en ninguna arista la linea recta escalada supera al length real.
    // Con los datos de prueba da aproximadamente 98.99 (arista D-F).
    double factor = std::numeric_limits<double>::infinity();
    for (int i = 0; i < pGrafo.getCantidadAristas(); i++) {
        const Arista& arista = pGrafo.getArista(i);
        double recta = distanciaEuclidiana(pGrafo.getVertice(arista.getOrigen()),
                                           pGrafo.getVertice(arista.getDestino()));
        if (recta > 0) {   // dos vertices en el mismo punto no sirven para escalar
            factor = std::min(factor, arista.getLongitud() / recta);
        }
    }
    // Si no hubo ninguna arista util, la heuristica vale 0 y A* funciona igual que Dijkstra.
    return std::isinf(factor) ? 0.0 : factor;
}

double RuteoAEstrella::calcularVelocidadMaxima(const Grafo& pGrafo) const {
    double maxima = 0.0;
    for (int i = 0; i < pGrafo.getCantidadAristas(); i++) {
        maxima = std::max(maxima, pGrafo.getArista(i).getVelocidad());
    }
    // Con 1.0 se evita dividir entre 0 si el grafo no tiene aristas.
    return maxima > 0 ? maxima : 1.0;
}
