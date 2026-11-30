// Vertice.h - un punto de la red de infraestructura del campus.
// Puede ser un edificio, una subestacion, un cruce, un tanque de agua, etc.
// Cada vertice sale de una linea de vertices.csv y guarda sus columnas:
//   id, name, x, y, type, priority
// Las coordenadas x, y sirven para dibujar el grafo y para la heuristica de A*.
// Esta clase solo guarda datos; no tiene logica.

#ifndef VERTICE_H
#define VERTICE_H

#include <string>

class Vertice {
public:
    Vertice(const std::string& pId, const std::string& pNombre, double pX, double pY,
            const std::string& pTipo, const std::string& pPrioridad)
        : id(pId), nombre(pNombre), x(pX), y(pY), tipo(pTipo), prioridad(pPrioridad) {}

    const std::string& getId() const { return id; }
    const std::string& getNombre() const { return nombre; }
    double getX() const { return x; }
    double getY() const { return y; }
    const std::string& getTipo() const { return tipo; }
    const std::string& getPrioridad() const { return prioridad; }

private:
    std::string id;          // identificador unico, por ejemplo "A"
    std::string nombre;      // nombre para mostrar, por ejemplo "Edificio A"
    double x;
    double y;
    std::string tipo;        // edificio, critico, cruce...
    std::string prioridad;   // alta, media o baja
};

#endif
