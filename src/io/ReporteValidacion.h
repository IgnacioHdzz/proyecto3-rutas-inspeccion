// ReporteValidacion.h - junta los problemas encontrados al cargar los CSV.
//
// Hay dos tipos de mensajes:
//   - Errores: algo esta mal en los datos (un numero mal escrito, un id
//     repetido, una arista hacia un vertice que no existe...). Con un solo
//     error la carga completa se rechaza.
//   - Advertencias: algo que conviene avisar pero que no impide cargar, por
//     ejemplo que la red no sea conexa.
//
// El CargadorCSV no se detiene en el primer error: los anota todos aqui con
// su archivo y su linea, asi el usuario puede corregir todo en una sola pasada.

#ifndef REPORTEVALIDACION_H
#define REPORTEVALIDACION_H

#include <string>
#include <vector>

class ReporteValidacion {
public:
    // Anota un error con el archivo y la linea donde aparecio.
    // Queda como: "aristas.csv linea 7, speed_limit debe ser mayor que 0".
    // La linea 0 se usa para errores de todo el archivo (por ejemplo, que no
    // se pudo abrir); en ese caso no se muestra numero de linea.
    void agregarError(const std::string& pArchivo, int pLinea, const std::string& pMensaje);

    // Anota una advertencia. No hace que la carga se rechace.
    void agregarAdvertencia(const std::string& pMensaje);

    // true si no se encontro ningun error (las advertencias no cuentan).
    bool esValido() const;

    const std::vector<std::string>& getErrores() const { return errores; }
    const std::vector<std::string>& getAdvertencias() const { return advertencias; }

    // Todo el reporte armado como texto para mostrarlo en pantalla.
    std::string toTexto() const;

private:
    std::vector<std::string> errores;
    std::vector<std::string> advertencias;
};

#endif
