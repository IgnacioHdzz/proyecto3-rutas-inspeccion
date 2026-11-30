#ifndef PANELMST_H
#define PANELMST_H

#include <QComboBox>
#include <QPushButton>

#include "gui/PanelBase.h"

// Panel de cobertura minima. Calcula el MST con Kruskal y lo resalta en el mapa.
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
