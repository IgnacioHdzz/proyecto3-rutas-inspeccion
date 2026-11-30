#ifndef PANELCIERRES_H
#define PANELCIERRES_H

#include <QComboBox>
#include <QListWidget>
#include <QPushButton>

#include "gui/PanelBase.h"

// Panel de simulacion de cierres. Lista de aristas cerrables con casillas,
// origen y destino de la ruta a evaluar, y boton para reabrir todo.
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
