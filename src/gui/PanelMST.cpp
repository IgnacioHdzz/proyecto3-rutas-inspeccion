// ============================================================
// PanelMST.cpp  -  pestana del arbol de expansion minima
// ============================================================

#include "gui/PanelMST.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>

// Color con que se pinta el MST en el mapa.
namespace {
const QColor COLOR_MST(30, 160, 120);
}

PanelMST::PanelMST(SistemaRed& pSistema, QWidget* pPadre) : PanelBase(pSistema, pPadre) {
    construirControles();
}

void PanelMST::construirControles() {
    comboCriterio = new QComboBox();
    comboCriterio->addItem("Distancia (longitud del tendido)");
    comboCriterio->addItem("Tiempo");
    botonCalcular = new QPushButton("Calcular MST con Kruskal");

    QLabel* nota = new QLabel("Red minima que conecta todos los puntos. "
                              "Las aristas cerradas no se consideran.");
    nota->setWordWrap(true);

    QGroupBox* grupo = new QGroupBox("Arbol de expansion minima");
    QFormLayout* formulario = new QFormLayout(grupo);
    formulario->addRow(nota);
    formulario->addRow("Criterio", comboCriterio);
    formulario->addRow(botonCalcular);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(grupo);
    layout->addStretch();

    connect(botonCalcular, &QPushButton::clicked, this, &PanelMST::alCalcularMST);
}

void PanelMST::alCalcularMST() {
    if (!sistema.hayDatos()) {
        emit textoGenerado("Primero cargue los datos desde Archivo > Cargar CSV.");
        return;
    }
    CriterioPeso criterio =
        comboCriterio->currentIndex() == 0 ? CriterioPeso::DISTANCIA : CriterioPeso::TIEMPO;
    ResultadoMST resultado = sistema.calcularMST(criterio);

    // Se limpia el mapa, se pintan las aristas del MST y se muestra el reporte.
    emit resaltadoLimpiado();
    emit aristasResaltadas(resultado.aristas, COLOR_MST);
    emit textoGenerado(QString::fromStdString(
        sistema.getReportesRed().textoMST(sistema.getGrafo(), resultado)));
}
