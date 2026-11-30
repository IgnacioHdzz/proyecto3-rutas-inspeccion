// ============================================================
// SistemaRed.cpp  -  implementacion de la fachada del sistema
// ============================================================

#include "servicios/SistemaRed.h"

#include "algoritmos/AnalizadorCriticos.h"
#include "algoritmos/RuteoAEstrella.h"
#include "algoritmos/RuteoDijkstra.h"

// Por defecto las rutas se calculan con Dijkstra.
SistemaRed::SistemaRed() : estrategia(std::make_unique<RuteoDijkstra>()) {}

ReporteValidacion SistemaRed::cargarDatos(const std::string& pRutaVertices,
                                          const std::string& pRutaAristas) {
    Grafo nuevo;
    ReporteValidacion reporte = cargador.cargar(pRutaVertices, pRutaAristas, nuevo);
    if (!reporte.esValido()) {
        return reporte;
    }

    grafo = nuevo;
    datosCargados = true;

    // Un grafo no conexo es valido pero se avisa
    if (!recorridos.esConexo(grafo)) {
        reporte.agregarAdvertencia("La red no es conexa, hay partes aisladas entre si.");
    }
    return reporte;
}

std::vector<int> SistemaRed::recorrer(const std::string& pOrigen, bool pUsarBFS) const {
    int origen = grafo.buscarIndice(pOrigen);
    if (origen < 0) {
        return {};
    }
    return pUsarBFS ? recorridos.bfs(grafo, origen) : recorridos.dfs(grafo, origen);
}

ResultadoComponentes SistemaRed::calcularComponentes(bool pUsarBFS) const {
    return pUsarBFS ? recorridos.componentesBFS(grafo) : recorridos.componentesDFS(grafo);
}

ResultadoCriticos SistemaRed::analizarCriticos() const {
    // Tarjan guarda estado interno durante el DFS, por eso se crea uno por consulta
    AnalizadorCriticos analizador;
    return analizador.analizar(grafo);
}

// Cambia la estrategia por la que se pidio. Como todos usan *estrategia,
// el cambio aplica a ruta, alternativa y cierres sin tocar nada mas.
void SistemaRed::setAlgoritmo(AlgoritmoRuteo pAlgoritmo) {
    if (pAlgoritmo == AlgoritmoRuteo::DIJKSTRA) {
        estrategia = std::make_unique<RuteoDijkstra>();
    } else {
        estrategia = std::make_unique<RuteoAEstrella>();
    }
}

ResultadoRuta SistemaRed::calcularRuta(const std::string& pOrigen, const std::string& pDestino,
                                       CriterioPeso pCriterio) const {
    int origen = grafo.buscarIndice(pOrigen);
    int destino = grafo.buscarIndice(pDestino);
    if (origen < 0 || destino < 0) {
        return ResultadoRuta();
    }
    return estrategia->calcularRuta(grafo, origen, destino, pCriterio);
}

ResultadoAlternativa SistemaRed::calcularAlternativa(const std::string& pOrigen,
                                                     const std::string& pDestino,
                                                     CriterioPeso pCriterio,
                                                     CriterioCritico pCriterioCritico) {
    int origen = grafo.buscarIndice(pOrigen);
    int destino = grafo.buscarIndice(pDestino);
    if (origen < 0 || destino < 0) {
        return ResultadoAlternativa();
    }
    // Los puentes hacen falta para elegir la arista critica "por puente" y
    // para saber si al quitarla no existe alternativa.
    ResultadoCriticos criticos = analizarCriticos();
    return buscadorAlternativa.buscar(grafo, *estrategia, origen, destino, pCriterio,
                                      pCriterioCritico, criticos);
}

ResultadoMST SistemaRed::calcularMST(CriterioPeso pCriterio) const {
    return arbolMinimo.calcularKruskal(grafo, pCriterio);
}

ResultadoDesvio SistemaRed::simularCierres(const std::string& pOrigen,
                                           const std::string& pDestino,
                                           CriterioPeso pCriterio,
                                           const std::vector<int>& pAristas,
                                           std::string& pMensaje) {
    int origen = grafo.buscarIndice(pOrigen);
    int destino = grafo.buscarIndice(pDestino);
    if (origen < 0 || destino < 0) {
        pMensaje = "Origen o destino invalido.";
        return ResultadoDesvio();
    }
    return simulador.simular(grafo, *estrategia, origen, destino, pCriterio, pAristas, pMensaje);
}

void SistemaRed::abrirTodas() {
    grafo.abrirTodas();
}
