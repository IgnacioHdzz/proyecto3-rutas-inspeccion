#ifndef PANELREPORTES_H
#define PANELREPORTES_H

#include <QPushButton>
#include <QSpinBox>

#include "gui/PanelBase.h"

// Panel de reportes. Top-k de vertices criticos y de puentes criticos.
class PanelReportes : public PanelBase {
    Q_OBJECT

public:
    explicit PanelReportes(SistemaRed& pSistema, QWidget* pPadre = nullptr);

private slots:
    void alTopVertices();
    void alTopPuentes();

private:
    void construirControles();

    QSpinBox* spinK = nullptr;
    QPushButton* botonTopVertices = nullptr;
    QPushButton* botonTopPuentes = nullptr;
};

#endif
