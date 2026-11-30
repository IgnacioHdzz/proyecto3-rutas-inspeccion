// ============================================================
// Arista.cpp  -  implementacion de la clase Arista
// ============================================================

#include "modelo/Arista.h"

// No hace falta revisar la division entre cero: el CargadorCSV rechaza
// cualquier arista con speed_limit menor o igual a 0.
double Arista::getTiempo() const {
    return longitud / velocidad;
}

double Arista::getPeso(CriterioPeso pCriterio) const {
    if (pCriterio == CriterioPeso::TIEMPO) {
        return getTiempo();
    }
    return longitud;
}

int Arista::getOtroExtremo(int pVertice) const {
    if (pVertice == origen) {
        return destino;
    }
    if (pVertice == destino) {
        return origen;
    }
    return -1;   // pVertice no es ninguno de los dos extremos
}
