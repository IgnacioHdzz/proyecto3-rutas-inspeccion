# Proyecto III: Rutas de inspección y puntos críticos en infraestructura de campus

**Estudiantes:** Patrick Zúñiga Arroyo (2025104944) e Ignacio Hernández
**Curso:** Estructuras de Datos, II Semestre 2026
**Lenguaje:** C++17 con interfaz gráfica en Qt 6

Programa que modela la red de infraestructura de un campus (calles internas, pasarelas, tuberías, cableado) como un **grafo valorado** y resuelve:

- **Conectividad:** recorridos BFS y DFS, componentes conexas, puentes y puntos de articulación (Tarjan).
- **Ruteo:** ruta óptima con Dijkstra y con A* (heurística euclidiana), por tiempo o por distancia, y ruta alternativa evitando la arista más crítica (por peso o por puente).
- **Cobertura mínima:** árbol de expansión mínima con Kruskal y Union-Find, con costo y porcentaje de ahorro.
- **Simulación de cierres:** cierre de una o varias aristas y desvío resultante (Δcosto, Δlongitud, Δtiempo).
- **Reportes:** top-k de vértices y puentes críticos, ruta óptima y alternativa con costo detallado, resumen del MST.
- **Impresión del grafo:** dibujo en la ventana y representación textual (lista de adyacencia).

El informe técnico, el manual de usuario y los casos de prueba están en `Proyecto 3 - Informe técnico, manual y casos de prueba.pdf` (y su versión `.docx`).

---

## Requisitos

| Pieza | Versión |
| --- | --- |
| Qt | 6.12.1, instalado en `C:\Qt\6.12.1` |
| Compilador | MinGW 15.1.0 64-bit (el que trae el instalador de Qt) |
| CMake y Ninja | Los que trae el instalador de Qt |
| Editor | Visual Studio Code con las extensiones **C/C++** y **CMake Tools** (de Microsoft) |

Las carpetas `C:\Qt\Tools\mingw1510_64\bin`, `C:\Qt\Tools\CMake_64\bin`, `C:\Qt\Tools\Ninja` y `C:\Qt\6.12.1\mingw_64\bin` tienen que estar en el PATH.

---

## Cómo compilar y ejecutar

1. Abrir esta carpeta en VS Code (**Archivo → Abrir carpeta**). Si aparece **Restricted Mode**, elegir **Manage → Trust**.
2. `Ctrl+Shift+P` → **CMake: Select a Kit** → el **GCC 15.1.0** de `C:\Qt\Tools\mingw1510_64`.
3. `Ctrl+Shift+P` → **CMake: Configure**.
4. **F7** para compilar y **Shift+F5** para ejecutar.

También se puede abrir `CMakeLists.txt` con Qt Creator y usar el kit *Desktop Qt 6.12.1 MinGW 64-bit*.

El `CMakeLists.txt` toma solo todos los `.cpp` y `.h` dentro de `src/`, y al compilar copia la carpeta `datos/` junto al ejecutable.

---

## Uso rápido

1. **Archivo → Cargar CSV...** Se abren dos ventanas seguidas: primero se elige `vertices.csv` y después `aristas.csv`.
2. Usar las pestañas de la izquierda: **Conectividad**, **Ruteo**, **MST**, **Cierres** y **Reportes**.
3. Los resultados salen como texto en la parte de abajo y resaltados con colores en el mapa.
4. **Archivo → Mostrar grafo en texto** imprime la lista de adyacencia.

En el mapa, las aristas de un solo sentido se ven punteadas y las cerradas en gris claro. Al pasar el mouse sobre un vértice o una arista se ven sus datos. La rueda del mouse hace zoom.

---

## Datos de prueba

| Carpeta | Contenido |
| --- | --- |
| `datos/pequeno` | Red de 7 vértices (A a G) y 8 aristas. La arista D-F es de un solo sentido. Tiene los resultados esperados en el informe. |
| `datos/campus` | Red más grande: 15 vértices y 19 aristas de un campus. |
| `datos/no-conexo` | Red de 7 vértices en 3 partes aisladas. Al cargarla se muestra una advertencia, y el MST da un bosque de 3 árboles. |
| `datos/con-errores` | Archivos con errores a propósito. La carga se rechaza y se listan los 6 errores con su línea. |

---

## Formato de entrada

`vertices.csv`

```
id,name,x,y,type,priority
A,Edificio A,0,0,edificio,alta
```

`aristas.csv`

```
u,v,length,speed_limit,oneway,can_close
A,B,400,30,false,true
```

- La primera línea es el encabezado. Las columnas pueden venir en cualquier orden.
- El tiempo de una arista es `length / speed_limit`.
- `oneway = true` significa que solo se puede ir de `u` a `v`.
- `can_close = true` significa que la arista se puede cerrar en la simulación.

Si hay cualquier error (columna faltante, campo vacío, número o booleano mal escrito, id repetido, arista hacia un vértice que no existe, `length` o `speed_limit` menor o igual a 0), la carga completa se rechaza y se muestran **todos** los errores con su archivo y su línea.

---

## Estructura del código

```
src/
  main.cpp
  modelo/      Vertice, Arista, Grafo (lista de adyacencia con índices)
  io/          CargadorCSV, ReporteValidacion
  algoritmos/  Recorridos (BFS/DFS), AnalizadorCriticos (Tarjan),
               EstrategiaRuteo, RuteoDijkstra, RuteoAEstrella,
               BuscadorRutaAlternativa, UnionFind, ArbolExpansionMinima,
               Resultados
  servicios/   SistemaRed (fachada), SimuladorCierres,
               ReportesRed, ReportesRuteo
  gui/         VentanaPrincipal, VistaGrafo y un panel por pestaña
```

El programa está dividido en capas: la interfaz (`gui`) solo habla con la fachada `SistemaRed`, y la lógica no conoce Qt. Dijkstra y A* implementan la misma interfaz (`EstrategiaRuteo`, patrón Strategy), así que la ruta alternativa y los cierres funcionan con cualquiera de los dos.
