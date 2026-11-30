// PanelMST.h - pestana "MST".
//
// Calcula el arbol de expansion minima con Kruskal, por distancia o por
// tiempo, lo pinta en verde en el mapa y muestra sus aristas, su costo y el
// porcentaje de ahorro contra la red completa.

#ifndef PANELMST_H
#define PANELMST_H

#include <QComboBox>
#include <QPushButton>

#include "gui/PanelBase.h"

class PanelMST : public PanelBase {
    Q_OBJECT

public:
    explicit PanelMST(SistemaRed& pSistema, QWidget* pPadre = nullptr);

private slots:
    void alCalcularMST();

private:
    void construirControles();

    QComboBox* comboCriterio = nullptr;
    QPushButton* botonCalcular = nullptr;
};

#endif
