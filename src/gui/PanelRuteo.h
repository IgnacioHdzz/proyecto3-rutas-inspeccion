// PanelRuteo.h - pestana "Ruteo" de la ventana principal.
//
// Permite elegir origen, destino, algoritmo (Dijkstra o A*) y criterio
// (tiempo o distancia), y tiene dos botones:
//   - Calcular ruta optima: pinta la ruta en azul y muestra su reporte.
//   - Calcular ruta alternativa: pinta la ruta principal en azul, la
//     alternativa en naranja y la arista que se evito en rojo.
//
// Como todos los paneles, hereda de PanelBase: le pide los calculos a
// SistemaRed y avisa a la ventana con senales para mostrar el texto y
// resaltar en el mapa. No conoce directamente el dibujo del grafo.

#ifndef PANELRUTEO_H
#define PANELRUTEO_H

#include <QComboBox>
#include <QPushButton>

#include "gui/PanelBase.h"

class PanelRuteo : public PanelBase {
    Q_OBJECT

public:
    explicit PanelRuteo(SistemaRed& pSistema, QWidget* pPadre = nullptr);

    // Se llama cada vez que se cargan datos nuevos: vuelve a llenar los
    // combos de origen y destino con los vertices de la red.
    void actualizar() override;

private slots:
    void alCalcularRuta();
    void alCalcularAlternativa();

private:
    // Crea los combos y botones, los acomoda y conecta los botones.
    void construirControles();

    QComboBox* comboOrigen = nullptr;
    QComboBox* comboDestino = nullptr;
    QComboBox* comboAlgoritmo = nullptr;         // Dijkstra o A*
    QComboBox* comboCriterio = nullptr;          // tiempo o distancia
    QComboBox* comboCriterioCritico = nullptr;   // por peso o por puente
    QPushButton* botonRuta = nullptr;
    QPushButton* botonAlternativa = nullptr;
};

#endif
