// VentanaPrincipal.h - la ventana del programa.
//
// Distribucion:
//   - izquierda: pestanas con los paneles (Conectividad, Ruteo, MST, Cierres
//     y Reportes);
//   - derecha arriba: el mapa del grafo (VistaGrafo);
//   - derecha abajo: el area de texto donde salen los reportes.
//
// El menu Archivo permite cargar los CSV y mostrar el grafo como texto.
// La ventana solo arma la interfaz y conecta las senales de los paneles con
// el mapa y con el area de texto; no hace calculos.

#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QTabWidget>
#include <vector>

#include "gui/PanelBase.h"
#include "gui/VistaGrafo.h"
#include "servicios/SistemaRed.h"

class VentanaPrincipal : public QMainWindow {
    Q_OBJECT

public:
    explicit VentanaPrincipal(QWidget* pPadre = nullptr);

private slots:
    // Pide vertices.csv y aristas.csv. Si la carga falla muestra los errores;
    // si sale bien dibuja el grafo y actualiza los combos de todos los paneles.
    void alCargarDatos();
    void alMostrarGrafoTexto();
    void alMostrarTexto(const QString& pTexto);
    void alGrafoModificado();

private:
    void construirMenu();
    void construirLayout();
    // Agrega una pestana y conecta sus senales con el mapa y el area de texto.
    void agregarPanel(PanelBase* pPanel, const QString& pTitulo);

    SistemaRed sistema;   // la logica del programa, compartida por los paneles
    VistaGrafo* vista = nullptr;
    QPlainTextEdit* salida = nullptr;
    QTabWidget* pestanas = nullptr;
    std::vector<PanelBase*> paneles;
};

#endif
