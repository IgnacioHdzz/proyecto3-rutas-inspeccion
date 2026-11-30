// ============================================================
// PanelCierres.cpp  -  pestana de simulacion de cierres
// ============================================================

#include "gui/PanelCierres.h"

#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>

// Colores de la ruta original, la nueva y las aristas cerradas.
namespace {
const QColor COLOR_ORIGINAL(150, 150, 150);
const QColor COLOR_NUEVA(40, 110, 220);
const QColor COLOR_CERRADA(210, 50, 50);
}

PanelCierres::PanelCierres(SistemaRed& pSistema, QWidget* pPadre)
    : PanelBase(pSistema, pPadre) {
    construirControles();
}

void PanelCierres::construirControles() {
    listaAristas = new QListWidget();
    listaAristas->setMinimumHeight(140);
    comboOrigen = new QComboBox();
    comboDestino = new QComboBox();
    comboAlgoritmo = new QComboBox();
    comboAlgoritmo->addItem("Dijkstra");
    comboAlgoritmo->addItem("A*");
    comboCriterio = new QComboBox();
    comboCriterio->addItem("Tiempo");
    comboCriterio->addItem("Distancia");
    botonSimular = new QPushButton("Cerrar marcadas y recalcular");
    botonAbrirTodas = new QPushButton("Reabrir todas las aristas");

    QGroupBox* grupoAristas = new QGroupBox("Aristas que se pueden cerrar");
    QVBoxLayout* columnaAristas = new QVBoxLayout(grupoAristas);
    columnaAristas->addWidget(listaAristas);

    QGroupBox* grupoRuta = new QGroupBox("Ruta a evaluar");
    QFormLayout* formulario = new QFormLayout(grupoRuta);
    formulario->addRow("Origen", comboOrigen);
    formulario->addRow("Destino", comboDestino);
    formulario->addRow("Algoritmo", comboAlgoritmo);
    formulario->addRow("Criterio", comboCriterio);
    formulario->addRow(botonSimular);
    formulario->addRow(botonAbrirTodas);

    QLabel* nota = new QLabel("Gris: ruta antes del cierre. Azul: ruta nueva. "
                              "Rojo: aristas cerradas.");
    nota->setWordWrap(true);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(grupoAristas);
    layout->addWidget(grupoRuta);
    layout->addWidget(nota);
    layout->addStretch();

    connect(botonSimular, &QPushButton::clicked, this, &PanelCierres::alSimular);
    connect(botonAbrirTodas, &QPushButton::clicked, this, &PanelCierres::alAbrirTodas);
}

void PanelCierres::actualizar() {
    llenarComboVertices(comboOrigen);
    llenarComboVertices(comboDestino);
    if (comboDestino->count() > 1) {
        comboDestino->setCurrentIndex(comboDestino->count() - 1);
    }
    llenarListaAristas();
}

void PanelCierres::llenarListaAristas() {
    listaAristas->clear();
    const Grafo& grafo = sistema.getGrafo();
    for (int i = 0; i < grafo.getCantidadAristas(); i++) {
        const Arista& arista = grafo.getArista(i);
        if (!arista.esCerrable()) {
            continue;
        }
        QString texto = QString::fromStdString(grafo.getVertice(arista.getOrigen()).getId() +
                                               " - " +
                                               grafo.getVertice(arista.getDestino()).getId());
        if (!arista.estaHabilitada()) {
            texto += "  (cerrada)";
        }
        QListWidgetItem* item = new QListWidgetItem(texto, listaAristas);
        item->setData(Qt::UserRole, i);  // indice de la arista en el grafo
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
}

void PanelCierres::alSimular() {
    if (!sistema.hayDatos()) {
        emit textoGenerado("Primero cargue los datos desde Archivo > Cargar CSV.");
        return;
    }
    // Indices de las aristas que el usuario marco en la lista.
    std::vector<int> marcadas;
    for (int i = 0; i < listaAristas->count(); i++) {
        QListWidgetItem* item = listaAristas->item(i);
        if (item->checkState() == Qt::Checked) {
            marcadas.push_back(item->data(Qt::UserRole).toInt());
        }
    }
    if (marcadas.empty()) {
        emit textoGenerado("Marque al menos una arista para cerrar.");
        return;
    }

    sistema.setAlgoritmo(comboAlgoritmo->currentIndex() == 0 ? AlgoritmoRuteo::DIJKSTRA
                                                             : AlgoritmoRuteo::A_ESTRELLA);
    CriterioPeso criterio =
        comboCriterio->currentIndex() == 0 ? CriterioPeso::TIEMPO : CriterioPeso::DISTANCIA;
    std::string mensaje;
    ResultadoDesvio desvio = sistema.simularCierres(
        idSeleccionado(comboOrigen), idSeleccionado(comboDestino), criterio, marcadas, mensaje);

    // Se redibuja para que las cerradas se vean en gris claro, y luego se pintan las rutas
    emit grafoModificado();
    emit aristasResaltadas(desvio.original.aristas, COLOR_ORIGINAL);
    emit aristasResaltadas(desvio.nueva.aristas, COLOR_NUEVA);
    emit verticesResaltados(desvio.nueva.vertices, COLOR_NUEVA);
    emit aristasResaltadas(sistema.getGrafo().getAristasCerradas(), COLOR_CERRADA);
    llenarListaAristas();

    std::string texto = sistema.getReportesRed().textoDesvio(sistema.getGrafo(), desvio);
    if (!mensaje.empty()) {
        texto += "\n" + mensaje;
    }
    emit textoGenerado(QString::fromStdString(texto));
}

void PanelCierres::alAbrirTodas() {
    if (!sistema.hayDatos()) {
        return;
    }
    sistema.abrirTodas();
    emit grafoModificado();
    llenarListaAristas();
    emit textoGenerado("Todas las aristas estan abiertas otra vez.");
}
