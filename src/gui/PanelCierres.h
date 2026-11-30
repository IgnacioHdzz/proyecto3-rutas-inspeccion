// PanelCierres.h - pestana "Cierres".
//
// Muestra la lista de aristas que se pueden cerrar (can_close = true) con una
// casilla cada una. El usuario marca las que quiere cerrar, elige origen,
// destino, algoritmo y criterio, y el panel muestra la ruta antes y despues
// del cierre con el desvio (cambio de costo, longitud y tiempo).
// En el mapa: gris la ruta original, azul la nueva y rojo las cerradas.
// Los cierres quedan aplicados hasta que se presiona "Reabrir todas".

#ifndef PANELCIERRES_H
#define PANELCIERRES_H

#include <QComboBox>
#include <QListWidget>
#include <QPushButton>

#include "gui/PanelBase.h"

class PanelCierres : public PanelBase {
    Q_OBJECT

public:
    explicit PanelCierres(SistemaRed& pSistema, QWidget* pPadre = nullptr);
    void actualizar() override;

private slots:
    void alSimular();
    void alAbrirTodas();

private:
    void construirControles();
    // Llena la lista con las aristas cerrables y marca las que ya estan cerradas.
    void llenarListaAristas();

    QListWidget* listaAristas = nullptr;  // solo las que tienen can_close = true
    QComboBox* comboOrigen = nullptr;
    QComboBox* comboDestino = nullptr;
    QComboBox* comboAlgoritmo = nullptr;
    QComboBox* comboCriterio = nullptr;
    QPushButton* botonSimular = nullptr;
    QPushButton* botonAbrirTodas = nullptr;
};

#endif
