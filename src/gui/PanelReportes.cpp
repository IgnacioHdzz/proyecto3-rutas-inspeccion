// ============================================================
// PanelReportes.cpp  -  pestana del top-k de elementos criticos
// ============================================================

#include "gui/PanelReportes.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>

// Color con que se resaltan los elementos criticos.
namespace {
const QColor COLOR_CRITICO(210, 50, 50);
}

PanelReportes::PanelReportes(SistemaRed& pSistema, QWidget* pPadre)
    : PanelBase(pSistema, pPadre) {
    construirControles();
}

void PanelReportes::construirControles() {
    spinK = new QSpinBox();
    spinK->setRange(1, 50);
    spinK->setValue(3);
    botonTopVertices = new QPushButton("Top-k vertices criticos");
    botonTopPuentes = new QPushButton("Top-k puentes criticos");

    QLabel* nota = new QLabel("Vertices: puntos de articulacion ordenados por grado.\n"
                              "Puentes: ordenados por el tamano de la parte que dejan aislada.");
    nota->setWordWrap(true);

    QGroupBox* grupo = new QGroupBox("Elementos criticos");
    QFormLayout* formulario = new QFormLayout(grupo);
    formulario->addRow("k", spinK);
    formulario->addRow(botonTopVertices);
    formulario->addRow(botonTopPuentes);
    formulario->addRow(nota);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(grupo);
    layout->addStretch();

    connect(botonTopVertices, &QPushButton::clicked, this, &PanelReportes::alTopVertices);
    connect(botonTopPuentes, &QPushButton::clicked, this, &PanelReportes::alTopPuentes);
}

void PanelReportes::alTopVertices() {
    if (!sistema.hayDatos()) {
        emit textoGenerado("Primero cargue los datos desde Archivo > Cargar CSV.");
        return;
    }
    const Grafo& grafo = sistema.getGrafo();
    const ReportesRed& reportes = sistema.getReportesRed();
    std::vector<std::pair<int, int>> top =
        reportes.topVerticesCriticos(grafo, sistema.analizarCriticos(), spinK->value());

    std::vector<int> vertices;
    for (const std::pair<int, int>& par : top) {
        vertices.push_back(par.first);
    }
    emit resaltadoLimpiado();
    emit verticesResaltados(vertices, COLOR_CRITICO);
    emit textoGenerado(QString::fromStdString(reportes.textoTopVertices(grafo, top)));
}

void PanelReportes::alTopPuentes() {
    if (!sistema.hayDatos()) {
        emit textoGenerado("Primero cargue los datos desde Archivo > Cargar CSV.");
        return;
    }
    const Grafo& grafo = sistema.getGrafo();
    const ReportesRed& reportes = sistema.getReportesRed();
    std::vector<InfoPuente> top =
        reportes.topPuentesCriticos(sistema.analizarCriticos(), spinK->value());

    std::vector<int> aristas;
    for (const InfoPuente& puente : top) {
        aristas.push_back(puente.arista);
    }
    emit resaltadoLimpiado();
    emit aristasResaltadas(aristas, COLOR_CRITICO);
    emit textoGenerado(QString::fromStdString(reportes.textoTopPuentes(grafo, top)));
}
