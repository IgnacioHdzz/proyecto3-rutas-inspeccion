// PanelConectividad.h - pestana "Conectividad".
//
// Tiene tres acciones:
//   - Recorrer: BFS o DFS desde el vertice elegido; muestra el orden de visita.
//   - Componentes conexas: pinta cada componente de un color distinto.
//   - Puentes y articulaciones: corre Tarjan y los marca en rojo.

#ifndef PANELCONECTIVIDAD_H
#define PANELCONECTIVIDAD_H

#include <QComboBox>
#include <QPushButton>

#include "gui/PanelBase.h"

class PanelConectividad : public PanelBase {
    Q_OBJECT

public:
    explicit PanelConectividad(SistemaRed& pSistema, QWidget* pPadre = nullptr);
    // Vuelve a llenar el combo de origen al cargar datos nuevos.
    void actualizar() override;

private slots:
    void alRecorrer();
    void alCalcularComponentes();
    void alAnalizarCriticos();

private:
    void construirControles();
    bool usarBFS() const;   // true si en el combo se eligio BFS

    QComboBox* comboOrigen = nullptr;
    QComboBox* comboTipoRecorrido = nullptr;  // BFS o DFS
    QPushButton* botonRecorrer = nullptr;
    QPushButton* botonComponentes = nullptr;
    QPushButton* botonCriticos = nullptr;
};

#endif
