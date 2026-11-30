// PanelBase.h - clase base de todos los paneles (las pestanas de la izquierda).
//
// Cada panel le pide los calculos a SistemaRed y avisa a la ventana lo que
// hay que mostrar por medio de senales de Qt: un texto para el area de
// reportes, aristas o vertices para resaltar en el mapa, limpiar el resaltado
// o volver a dibujar el grafo. La VentanaPrincipal conecta esas senales con
// el mapa y con el area de texto. Asi los paneles no conocen el dibujo del grafo.
//
// Tambien tiene las funciones comunes para llenar y leer los combos de vertices.

#ifndef PANELBASE_H
#define PANELBASE_H

#include <QColor>
#include <QComboBox>
#include <QString>
#include <QWidget>
#include <vector>

#include "servicios/SistemaRed.h"

class PanelBase : public QWidget {
    Q_OBJECT

public:
    explicit PanelBase(SistemaRed& pSistema, QWidget* pPadre = nullptr);

    // La ventana lo llama cada vez que se cargan datos nuevos.
    // Sirve por ejemplo para volver a llenar los combos de vertices
    virtual void actualizar() {}

signals:
    // Senales que escucha la VentanaPrincipal.
    void textoGenerado(const QString& pTexto);
    void aristasResaltadas(const std::vector<int>& pAristas, const QColor& pColor);
    void verticesResaltados(const std::vector<int>& pVertices, const QColor& pColor);
    void resaltadoLimpiado();
    void grafoModificado();  // por ejemplo despues de cerrar o abrir aristas

protected:
    // Llena el combo con "A - Edificio A" y guarda el id como dato interno
    void llenarComboVertices(QComboBox* pCombo) const;

    // Id del vertice elegido en un combo llenado con llenarComboVertices
    std::string idSeleccionado(const QComboBox* pCombo) const;

    SistemaRed& sistema;   // el mismo para todos los paneles
};

#endif
