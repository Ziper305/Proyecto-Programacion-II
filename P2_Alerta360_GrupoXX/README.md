# Alerta360 — Centro inteligente de incidencias técnicas de campus

**Programación II · Proyecto Integrador 02 · UNIVALLE**
Integrantes: Roger Trujillo Cortina, Andrea Contreras Gallo, José Carlos Egüez Mariscal, Luis Adrian Mejia Contreras, Andrea Aracely Pérez Villagomez

## Compilación
```bash
g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360
./alerta360
```
También: `make` (programa), `make test` (pruebas unitarias con AddressSanitizer), `make pruebas` (las 14 pruebas).
Las pruebas se reproducen con `bash pruebas/ejecutar_pruebas.sh`; las entradas se generan con `python3 pruebas/generar_entradas.py`.

## Estructura del proyecto
| Archivo | Rol |
|---|---|
| `Incidencia.h/.cpp` | Modelo de dominio (enums, campos, ruta) |
| `ListaIncidencias` | Lista doble, **propietaria** de los registros |
| `ColaIngreso` | Cola FIFO enlazada de IDs |
| `IndiceBST` | BST por ID (punteros no propietarios) |
| `HeapPrioridad` | Heap máximo (gravedad desc., secuencia asc.) |
| `PilaDeshacer` | Pila LIFO (id, gravedadAnterior) |
| `GrafoCampus` | Matriz 8×8 no dirigida + Dijkstra |
| `SistemaAlerta` | Coordinación y reglas de consistencia |
| `Menu`, `main.cpp` | Consola |
| `Informe_Tecnico_Alerta360.pdf` | Informe técnico (7 páginas) |
| `pruebas/` | Entradas, salidas, `RESULTADOS.md`, pruebas unitarias |

## Guía del menú
| Opción | Qué hace |
|---|---|
| 01 Registrar | Pide ID, tipo (1–6), descripción (10–120) y zona (1–7). Queda RECIBIDA en lista, BST y cola. |
| 02 Clasificar siguiente | Toma el más antiguo de la cola (salta canceladas), pide gravedad 1–5 → PENDIENTE en heap. |
| 03 Cambiar gravedad | Solo PENDIENTE; apila la gravedad anterior y reordena el heap. |
| 04 Deshacer gravedad | Revierte la última corrección si la incidencia sigue PENDIENTE; si no, descarta la entrada. |
| 05 Asignar siguiente | Máximo del heap + Dijkstra desde 0. Si no hay ruta, se rechaza y queda PENDIENTE. |
| 06 Resolver | Solo ASIGNADA → RESUELTA. |
| 07 Cancelar | Solo RECIBIDA o PENDIENTE. |
| 08 Buscar por ID | Búsqueda en el BST; muestra campos, estado y ruta. |
| 09 Listados | Lista adelante/atrás, conteo por estado, próximos 5 del heap (sin modificarlo). |
| 10 Gestionar rutas | 1 ver conexiones/matriz · 2 modificar costo · 3 cerrar vía · 4 restaurar vía · 5 consultar ruta. |
| 11 Diagnóstico | Altura e inorden del BST, verificación de consistencia. |
| 00 Salir | Libera la memoria y muestra cuántos nodos liberó cada estructura. |

## Grafo inicial (no dirigido, minutos)
Nodos: 0 Central de soporte · 1 Biblioteca · 2 Laboratorios · 3 Coliseo · 4 Residencias · 5 Cafetería · 6 Centro de salud · 7 Estadio

| Vía | Costo | Vía | Costo | Vía | Costo |
|---|---|---|---|---|---|
| 0–1 | 4 | 1–3 | 5 | 3–5 | 6 |
| 0–2 | 2 | 2–3 | 8 | 4–5 | 3 |
| 1–2 | 1 | 2–4 | 10 | 4–6 | 1 |
| 3–4 | 2 | 5–7 | 4 | 6–7 | 2 |

Ausencia de vía = −1; diagonal = 0. Rutas de control: 0→3 = 8 min (0→2→1→3); 0→7 = 13 min (0→2→1→3→4→6→7).
