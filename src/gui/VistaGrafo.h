// VistaGrafo.h - dibujo del grafo dentro de la ventana (la forma "grafica"
// de imprimir el grafo que pide el enunciado, sin usar GraphViz).
//
//   - Cada vertice es un circulo en su posicion (x, y) del CSV, escalada
//     al tamano de la escena.
//   - Las aristas de un solo sentido se dibujan punteadas y las cerradas en
//     gris claro.
//   - Al pasar el mouse sobre un vertice o una arista se ven sus datos.
//   - La rueda del mouse hace zoom y se puede arrastrar el mapa.
//
// Los paneles resaltan rutas, puentes, articulaciones o el MST pintando las
// aristas y los vertices con colores.

#ifndef VISTAGRAFO_H
#define VISTAGRAFO_H

#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <vector>

#include "modelo/Grafo.h"

class VistaGrafo : public QGraphicsView {
    Q_OBJECT

public:
    explicit VistaGrafo(QWidget* pPadre = nullptr);

    // Borra lo anterior y dibuja el grafo completo.
    void dibujar(const Grafo& pGrafo);
    // Pintan del color pedido las aristas o vertices de la lista (por indice).
    void resaltarAristas(const std::vector<int>& pAristas, const QColor& pColor);
    void resaltarVertices(const std::vector<int>& pVertices, const QColor& pColor);

    // Vuelve a dibujar el ultimo grafo sin resaltados
    void limpiarResaltado();

protected:
    void resizeEvent(QResizeEvent* pEvento) override;
    void wheelEvent(QWheelEvent* pEvento) override;

private:
    void ajustarVista();

    QGraphicsScene* escena;
    const Grafo* grafoActual = nullptr;
    std::vector<QGraphicsLineItem*> lineas;      // una por arista, mismo indice
    std::vector<QGraphicsEllipseItem*> circulos; // uno por vertice, mismo indice
};

#endif
