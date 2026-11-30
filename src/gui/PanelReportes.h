// PanelReportes.h - pestana "Reportes".
//
// Muestra el top-k de elementos criticos, con k elegido por el usuario:
//   - vertices: puntos de articulacion ordenados por grado;
//   - puentes: ordenados por el tamano de la parte de la red que dejan
//     aislada si se quitan.
// Los elementos del top se resaltan en rojo en el mapa.

#ifndef PANELREPORTES_H
#define PANELREPORTES_H

#include <QPushButton>
#include <QSpinBox>

#include "gui/PanelBase.h"

class PanelReportes : public PanelBase {
    Q_OBJECT

public:
    explicit PanelReportes(SistemaRed& pSistema, QWidget* pPadre = nullptr);

private slots:
    void alTopVertices();
    void alTopPuentes();

private:
    void construirControles();

    QSpinBox* spinK = nullptr;   // cuantos elementos mostrar (k)
    QPushButton* botonTopVertices = nullptr;
    QPushButton* botonTopPuentes = nullptr;
};

#endif
