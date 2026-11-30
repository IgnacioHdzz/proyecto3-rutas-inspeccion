// ============================================================
// ReporteValidacion.cpp  -  implementacion del reporte de carga
// ============================================================

#include "io/ReporteValidacion.h"

#include <sstream>

void ReporteValidacion::agregarError(const std::string& pArchivo, int pLinea,
                                     const std::string& pMensaje) {
    if (pLinea > 0) {
        errores.push_back(pArchivo + " linea " + std::to_string(pLinea) + ", " + pMensaje);
    } else {
        errores.push_back(pArchivo + ", " + pMensaje);   // error de todo el archivo
    }
}

void ReporteValidacion::agregarAdvertencia(const std::string& pMensaje) {
    advertencias.push_back(pMensaje);
}

bool ReporteValidacion::esValido() const {
    return errores.empty();
}

std::string ReporteValidacion::toTexto() const {
    std::ostringstream texto;

    // Primero el resultado de la carga y la lista de errores, uno por linea.
    if (esValido()) {
        texto << "Carga exitosa.\n";
    } else {
        texto << "Carga rechazada, se encontraron " << errores.size()
              << (errores.size() == 1 ? " error:\n" : " errores:\n");
        for (const std::string& error : errores) {
            texto << "  - " << error << "\n";
        }
    }

    // Despues las advertencias, si hay.
    if (!advertencias.empty()) {
        texto << "Advertencias:\n";
        for (const std::string& advertencia : advertencias) {
            texto << "  - " << advertencia << "\n";
        }
    }
    return texto.str();
}
