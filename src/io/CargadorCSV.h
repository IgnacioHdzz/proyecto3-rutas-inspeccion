// CargadorCSV.h - lee vertices.csv y aristas.csv y construye el Grafo.
//
// Formato esperado (la primera linea de cada archivo es el encabezado):
//   vertices.csv: id,name,x,y,type,priority
//   aristas.csv:  u,v,length,speed_limit,oneway,can_close
// Las columnas pueden venir en cualquier orden, porque se buscan por nombre.
//
// Validaciones de cada linea:
//   - que esten todas las columnas obligatorias,
//   - que ningun campo venga vacio,
//   - que x, y, length y speed_limit sean numeros,
//   - que oneway y can_close sean true o false,
//   - que no haya ids de vertice repetidos,
//   - que las aristas solo usen vertices que existen,
//   - que length y speed_limit sean mayores que 0.
//
// La carga es "todo o nada": se arma un grafo temporal y solo se copia al
// grafo real si no hubo ningun error. Asi el programa nunca trabaja con datos
// a medias. Aun asi se revisan todas las lineas de los dos archivos, para que
// el reporte traiga todos los errores juntos y no solo el primero.

#ifndef CARGADORCSV_H
#define CARGADORCSV_H

#include <string>
#include <vector>

#include "io/ReporteValidacion.h"
#include "modelo/Grafo.h"

class CargadorCSV {
public:
    // Carga los dos archivos. Si no hay errores, pGrafo queda con la red nueva.
    // Si hay errores, pGrafo no se toca. En los dos casos devuelve el reporte.
    ReporteValidacion cargar(const std::string& pRutaVertices, const std::string& pRutaAristas,
                             Grafo& pGrafo) const;

private:
    // Leen cada archivo linea por linea, validan y agregan al grafo lo que es valido.
    // Los errores que encuentran se anotan en pReporte.
    void cargarVertices(const std::string& pRuta, Grafo& pGrafo,
                        ReporteValidacion& pReporte) const;
    void cargarAristas(const std::string& pRuta, Grafo& pGrafo,
                       ReporteValidacion& pReporte) const;

    // Revisa que el encabezado tenga todas las columnas requeridas y guarda en
    // pPosiciones en que posicion esta cada una (-1 si falta). Gracias a esto
    // el archivo funciona aunque las columnas vengan en otro orden.
    // Devuelve false si falta alguna columna.
    bool leerEncabezado(const std::string& pLinea,
                        const std::vector<std::string>& pColumnasRequeridas,
                        std::vector<int>& pPosiciones) const;

    // Parte una linea en campos usando el separador. Respeta las comillas, asi
    // un nombre como "Lab, piso 2" queda como un solo campo.
    std::vector<std::string> separar(const std::string& pLinea, char pSeparador) const;

    // Quita los espacios y saltos de linea al inicio y al final.
    std::string recortar(const std::string& pTexto) const;

    // Convierten texto a numero o a booleano. Devuelven false si el texto no es
    // valido; en ese caso pResultado no se modifica.
    bool convertirDouble(const std::string& pTexto, double& pResultado) const;
    bool convertirBool(const std::string& pTexto, bool& pResultado) const;
};

#endif
