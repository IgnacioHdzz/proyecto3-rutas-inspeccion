// ============================================================
// ReportesRed.cpp  -  top-k de criticos y texto de los reportes de la red
// ============================================================

#include "servicios/ReportesRed.h"

#include <algorithm>
#include <iomanip>
#include <sstream>

// Funciones de ayuda que solo se usan en este archivo.
namespace {

// "A, B, C" a partir de una lista de indices de vertices
std::string listaIds(const Grafo& pGrafo, const std::vector<int>& pVertices) {
    std::ostringstream texto;
    for (size_t i = 0; i < pVertices.size(); i++) {
        texto << (i > 0 ? ", " : "") << pGrafo.getVertice(pVertices[i]).getId();
    }
    return texto.str();
}

// Un numero con dos decimales.
std::string numero(double pValor) {
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(2) << pValor;
    return texto.str();
}

// Numero con signo, para los deltas ("+13.33" o "-5.00")
std::string delta(double pValor) {
    return (pValor >= 0 ? "+" : "") + numero(pValor);
}

// Nombre de una arista con los ids de sus extremos: "A - C".
std::string nombreArista(const Grafo& pGrafo, int pArista) {
    const Arista& arista = pGrafo.getArista(pArista);
    return pGrafo.getVertice(arista.getOrigen()).getId() + " - " +
           pGrafo.getVertice(arista.getDestino()).getId();
}

// Secuencia de nodos de una ruta: "A -> C -> D".
std::string secuenciaRuta(const Grafo& pGrafo, const ResultadoRuta& pRuta) {
    std::ostringstream texto;
    for (size_t i = 0; i < pRuta.vertices.size(); i++) {
        texto << (i > 0 ? " -> " : "") << pGrafo.getVertice(pRuta.vertices[i]).getId();
    }
    return texto.str();
}

}

std::vector<std::pair<int, int>> ReportesRed::topVerticesCriticos(
    const Grafo& pGrafo, const ResultadoCriticos& pCriticos, int pK) const {
    std::vector<std::pair<int, int>> top;
    for (int vertice : pCriticos.articulaciones) {
        top.push_back({vertice, pGrafo.getGrado(vertice)});
    }
    // Mayor grado primero. Un punto de articulacion con mas conexiones afecta a mas tramos
    std::stable_sort(top.begin(), top.end(),
                     [](const std::pair<int, int>& pA, const std::pair<int, int>& pB) {
                         return pA.second > pB.second;
                     });
    if (pK >= 0 && static_cast<int>(top.size()) > pK) {
        top.resize(pK);
    }
    return top;
}

std::vector<InfoPuente> ReportesRed::topPuentesCriticos(const ResultadoCriticos& pCriticos,
                                                        int pK) const {
    std::vector<InfoPuente> top = pCriticos.puentes;
    // El puente mas critico es el que separa el pedazo mas grande de la red.
    // Por eso se ordena por el lado menor, el que queda aislado
    std::stable_sort(top.begin(), top.end(), [](const InfoPuente& pA, const InfoPuente& pB) {
        return pA.tamanoMenor > pB.tamanoMenor;
    });
    if (pK >= 0 && static_cast<int>(top.size()) > pK) {
        top.resize(pK);
    }
    return top;
}

std::string ReportesRed::textoRecorrido(const Grafo& pGrafo,
                                        const std::vector<int>& pOrden) const {
    if (pOrden.empty()) {
        return "No se pudo hacer el recorrido.";
    }
    std::ostringstream texto;
    texto << "Orden de visita (" << pOrden.size() << " de " << pGrafo.getCantidadVertices()
          << " vertices):\n" << listaIds(pGrafo, pOrden) << "\n";
    if (static_cast<int>(pOrden.size()) < pGrafo.getCantidadVertices()) {
        texto << "\nNo se alcanzaron todos los vertices, la red no es conexa.\n";
    }
    return texto.str();
}

std::string ReportesRed::textoComponentes(const Grafo& pGrafo,
                                          const ResultadoComponentes& pComponentes) const {
    std::ostringstream texto;
    size_t cantidad = pComponentes.componentes.size();
    texto << "Componentes conexas: " << cantidad
          << (cantidad == 1 ? " (la red es conexa)\n\n" : " (la red NO es conexa)\n\n");
    for (size_t i = 0; i < cantidad; i++) {
        const std::vector<int>& componente = pComponentes.componentes[i];
        texto << "Componente " << (i + 1) << " (" << componente.size() << " vertices): "
              << listaIds(pGrafo, componente) << "\n";
    }
    return texto.str();
}

std::string ReportesRed::textoCriticos(const Grafo& pGrafo,
                                       const ResultadoCriticos& pCriticos) const {
    std::ostringstream texto;
    texto << "Puntos de articulacion: " << pCriticos.articulaciones.size() << "\n";
    if (pCriticos.articulaciones.empty()) {
        texto << "  Ninguno. Quitar un solo vertice no divide la red.\n";
    }
    for (int vertice : pCriticos.articulaciones) {
        const Vertice& v = pGrafo.getVertice(vertice);
        texto << "  " << v.getId() << " (" << v.getNombre() << ")\n";
    }

    texto << "\nPuentes: " << pCriticos.puentes.size() << "\n";
    if (pCriticos.puentes.empty()) {
        texto << "  Ninguno. Toda arista tiene un camino alternativo.\n";
    }
    for (const InfoPuente& puente : pCriticos.puentes) {
        texto << "  " << nombreArista(pGrafo, puente.arista) << "  al quitarlo la red se divide en "
              << puente.tamanoMenor << " y " << puente.tamanoMayor << " vertices\n";
    }
    return texto.str();
}

std::string ReportesRed::textoTopVertices(const Grafo& pGrafo,
                                          const std::vector<std::pair<int, int>>& pTop) const {
    std::ostringstream texto;
    texto << "Top " << pTop.size() << " vertices criticos (puntos de articulacion por grado)\n\n";
    if (pTop.empty()) {
        texto << "No hay puntos de articulacion en la red.\n";
    }
    for (size_t i = 0; i < pTop.size(); i++) {
        const Vertice& v = pGrafo.getVertice(pTop[i].first);
        texto << (i + 1) << ". " << v.getId() << " (" << v.getNombre() << "), grado "
              << pTop[i].second << "\n";
    }
    return texto.str();
}

std::string ReportesRed::textoTopPuentes(const Grafo& pGrafo,
                                         const std::vector<InfoPuente>& pTop) const {
    std::ostringstream texto;
    texto << "Top " << pTop.size()
          << " puentes criticos (por tamano de la parte que queda aislada)\n\n";
    if (pTop.empty()) {
        texto << "No hay puentes en la red.\n";
    }
    for (size_t i = 0; i < pTop.size(); i++) {
        texto << (i + 1) << ". " << nombreArista(pGrafo, pTop[i].arista) << ", aisla "
              << pTop[i].tamanoMenor << (pTop[i].tamanoMenor == 1 ? " vertice" : " vertices")
              << " del resto (" << pTop[i].tamanoMayor << ")\n";
    }
    return texto.str();
}

std::string ReportesRed::textoMST(const Grafo& pGrafo, const ResultadoMST& pMST) const {
    std::ostringstream texto;
    texto << "Arbol de expansion minima (Kruskal)\n";
    if (pMST.cantidadComponentes > 1) {
        texto << "La red no es conexa, el resultado es un bosque de " << pMST.cantidadComponentes
              << " arboles.\n";
    }
    texto << "\nAristas (" << pMST.aristas.size() << "):\n";
    for (int indice : pMST.aristas) {
        const Arista& arista = pGrafo.getArista(indice);
        texto << "  " << std::left << std::setw(10) << nombreArista(pGrafo, indice)
              << " longitud " << numero(arista.getLongitud()) << ", tiempo "
              << numero(arista.getTiempo()) << "\n";
    }
    texto << "\n" << std::left << std::setw(26) << "Costo del MST:" << numero(pMST.costoTotal)
          << "\n";
    texto << std::setw(26) << "Costo de la red completa:" << numero(pMST.costoRed) << "\n";
    texto << std::setw(26) << "Ahorro:" << numero(pMST.porcentajeAhorro) << " %\n";
    return texto.str();
}

std::string ReportesRed::textoDesvio(const Grafo& pGrafo, const ResultadoDesvio& pDesvio) const {
    std::ostringstream texto;
    texto << "Simulacion de cierres\n\nAristas cerradas: ";
    if (pDesvio.aristasCerradas.empty()) {
        texto << "ninguna nueva";
    }
    for (size_t i = 0; i < pDesvio.aristasCerradas.size(); i++) {
        texto << (i > 0 ? ", " : "") << nombreArista(pGrafo, pDesvio.aristasCerradas[i]);
    }
    texto << "\n\n";

    if (!pDesvio.original.encontrada) {
        texto << "Ya antes de los cierres no habia ruta entre el origen y el destino.\n";
        return texto.str();
    }
    texto << "Ruta original: " << secuenciaRuta(pGrafo, pDesvio.original) << "\n";
    if (!pDesvio.nueva.encontrada) {
        texto << "Ruta nueva:    no existe, el destino queda inalcanzable.\n";
        return texto.str();
    }
    texto << "Ruta nueva:    " << secuenciaRuta(pGrafo, pDesvio.nueva) << "\n\n";

    texto << std::left << std::setw(12) << "" << std::right << std::setw(12) << "Original"
          << std::setw(12) << "Nueva" << std::setw(12) << "Desvio" << "\n";
    texto << std::left << std::setw(12) << "Costo" << std::right << std::setw(12)
          << numero(pDesvio.original.costo) << std::setw(12) << numero(pDesvio.nueva.costo)
          << std::setw(12) << delta(pDesvio.deltaCosto) << "\n";
    texto << std::left << std::setw(12) << "Longitud" << std::right << std::setw(12)
          << numero(pDesvio.original.longitudTotal) << std::setw(12)
          << numero(pDesvio.nueva.longitudTotal) << std::setw(12)
          << delta(pDesvio.deltaLongitud) << "\n";
    texto << std::left << std::setw(12) << "Tiempo" << std::right << std::setw(12)
          << numero(pDesvio.original.tiempoTotal) << std::setw(12)
          << numero(pDesvio.nueva.tiempoTotal) << std::setw(12) << delta(pDesvio.deltaTiempo)
          << "\n";
    return texto.str();
}
