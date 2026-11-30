// SistemaRed.h - fachada del sistema.
//
// Es el unico punto de entrada de la interfaz a la logica: los paneles le
// piden todo a esta clase y nunca llaman a un algoritmo directamente. Asi la
// interfaz no conoce los algoritmos y la logica no conoce Qt.
//
// Guarda el grafo cargado y un objeto de cada clase de algoritmo. Recibe los
// ids de texto que elige el usuario ("A"), los traduce a indices y delega en
// la clase que corresponde.
//
// La estrategia de ruteo (Dijkstra o A*) se guarda como un puntero a
// EstrategiaRuteo. Cambiarla con setAlgoritmo afecta a la ruta optima, a la
// ruta alternativa y a la simulacion de cierres.

#ifndef SISTEMARED_H
#define SISTEMARED_H

#include <memory>
#include <string>
#include <vector>

#include "algoritmos/ArbolExpansionMinima.h"
#include "algoritmos/BuscadorRutaAlternativa.h"
#include "algoritmos/EstrategiaRuteo.h"
#include "algoritmos/Recorridos.h"
#include "algoritmos/Resultados.h"
#include "io/CargadorCSV.h"
#include "modelo/Grafo.h"
#include "servicios/ReportesRed.h"
#include "servicios/ReportesRuteo.h"
#include "servicios/SimuladorCierres.h"

// Algoritmo con que se calculan las rutas.
enum class AlgoritmoRuteo { DIJKSTRA, A_ESTRELLA };

class SistemaRed {
public:
    SistemaRed();

    // Carga los dos CSV. Si tienen errores, el grafo actual se conserva sin
    // cambios. Si la red nueva no es conexa se agrega una advertencia.
    ReporteValidacion cargarDatos(const std::string& pRutaVertices,
                                  const std::string& pRutaAristas);
    bool hayDatos() const { return datosCargados; }
    const Grafo& getGrafo() const { return grafo; }

    // Conectividad: recorrido desde un origen, componentes conexas y Tarjan.
    std::vector<int> recorrer(const std::string& pOrigen, bool pUsarBFS) const;
    ResultadoComponentes calcularComponentes(bool pUsarBFS) const;
    ResultadoCriticos analizarCriticos() const;

    // Ruteo. Si el origen o el destino no existen devuelven un resultado vacio.
    // calcularAlternativa obtiene los puentes con analizarCriticos.
    void setAlgoritmo(AlgoritmoRuteo pAlgoritmo);
    ResultadoRuta calcularRuta(const std::string& pOrigen, const std::string& pDestino,
                               CriterioPeso pCriterio) const;
    ResultadoAlternativa calcularAlternativa(const std::string& pOrigen,
                                             const std::string& pDestino,
                                             CriterioPeso pCriterio,
                                             CriterioCritico pCriterioCritico);

    // Cobertura minima con Kruskal.
    ResultadoMST calcularMST(CriterioPeso pCriterio) const;

    // Cierres. Usan la estrategia de ruteo elegida con setAlgoritmo. En pMensaje
    // quedan los avisos (aristas no cerrables, destino inalcanzable).
    // abrirTodas deshace todos los cierres.
    ResultadoDesvio simularCierres(const std::string& pOrigen, const std::string& pDestino,
                                   CriterioPeso pCriterio, const std::vector<int>& pAristas,
                                   std::string& pMensaje);
    void abrirTodas();

    // Objetos que arman el texto de los reportes.
    const ReportesRed& getReportesRed() const { return reportesRed; }
    const ReportesRuteo& getReportesRuteo() const { return reportesRuteo; }

private:
    Grafo grafo;
    bool datosCargados = false;
    std::unique_ptr<EstrategiaRuteo> estrategia;   // Dijkstra al iniciar

    CargadorCSV cargador;
    Recorridos recorridos;
    BuscadorRutaAlternativa buscadorAlternativa;
    ArbolExpansionMinima arbolMinimo;
    SimuladorCierres simulador;
    ReportesRed reportesRed;
    ReportesRuteo reportesRuteo;
};

#endif
