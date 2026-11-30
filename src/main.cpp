// ============================================================
// main.cpp  -  punto de entrada del programa
// ============================================================

#include <QApplication>

#include "gui/VentanaPrincipal.h"

// Crea la aplicacion de Qt, abre la ventana principal y se queda esperando
// las acciones del usuario hasta que cierre la ventana.
int main(int argc, char* argv[]) {
    QApplication aplicacion(argc, argv);
    VentanaPrincipal ventana;
    ventana.show();
    return aplicacion.exec();
}
