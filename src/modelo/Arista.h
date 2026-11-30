// Arista.h - una conexion entre dos vertices de la red (calle, pasarela,
// tuberia, cableado...). Cada arista sale de una linea de aristas.csv.
//
// Guarda los extremos como indices dentro del Grafo (0, 1, 2...) y no como
// ids de texto. Asi los algoritmos trabajan con vectores en vez de buscar
// textos en un mapa cada vez.
//
// Datos importantes:
//   - unSentido (oneway): si es true, solo se puede ir de origen a destino.
//   - cerrable (can_close): si la arista se puede cerrar en una simulacion.
//   - habilitada: false mientras la arista esta cerrada. Cerrar una arista es
//     solo apagar esta bandera, asi no hay que copiar ni modificar el grafo.

#ifndef ARISTA_H
#define ARISTA_H

// Con que se mide lo que "cuesta" recorrer una arista.
// Los algoritmos reciben este valor, asi una sola implementacion sirve
// para calcular la ruta mas rapida o la mas corta.
enum class CriterioPeso { TIEMPO, DISTANCIA };

class Arista {
public:
    // Toda arista empieza habilitada (abierta).
    Arista(int pOrigen, int pDestino, double pLongitud, double pVelocidad,
           bool pUnSentido, bool pCerrable)
        : origen(pOrigen), destino(pDestino), longitud(pLongitud), velocidad(pVelocidad),
          unSentido(pUnSentido), cerrable(pCerrable), habilitada(true) {}

    int getOrigen() const { return origen; }
    int getDestino() const { return destino; }
    double getLongitud() const { return longitud; }
    double getVelocidad() const { return velocidad; }
    bool esUnSentido() const { return unSentido; }
    bool esCerrable() const { return cerrable; }
    bool estaHabilitada() const { return habilitada; }
    void setHabilitada(bool pHabilitada) { habilitada = pHabilitada; }

    // Tiempo que toma recorrer la arista: longitud / velocidad.
    double getTiempo() const;

    // Costo de la arista segun el criterio: el tiempo o la longitud.
    double getPeso(CriterioPeso pCriterio) const;

    // Recibe uno de los extremos y devuelve el otro. Si se le pasa el origen
    // devuelve el destino y al reves. Si el vertice no es extremo devuelve -1.
    // Se usa al recorrer el grafo para "cruzar" la arista.
    int getOtroExtremo(int pVertice) const;

private:
    int origen;          // indice del vertice u
    int destino;         // indice del vertice v
    double longitud;     // length
    double velocidad;    // speed_limit
    bool unSentido;      // oneway
    bool cerrable;       // can_close
    bool habilitada;     // false cuando esta cerrada
};

#endif
