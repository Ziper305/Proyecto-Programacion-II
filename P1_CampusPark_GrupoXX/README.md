# CampusPark — Sistema de control de estacionamiento universitario

**Programación II · Proyecto Integrador 01 · UNIVALLE**
**Entrega:** lunes 30 de noviembre de 2026

**Integrantes:**
- Roger Trujillo Cortina
- Andrea Contreras Gallo
- José Carlos Egüez Mariscal
- Luis Adrián Mejia Contreras
- Andrea Aracely Pérez Villagomez
---

## 1. Objetivo

Controlar un estacionamiento de 2 a 4 pisos y 3 a 10 plazas por piso: registrando ingresos y salidas, calculando tarifas por horas iniciadas, administrando plazas en mantenimiento y generando reportes de ocupación, historial, ranking de cobros y cierre del día. Solo se usan fundamentos: entrada/salida, operadores, condicionales, ciclos, funciones, arreglos y matrices de tamaño fijo. No se usaron `vector`, `list`, `map`, `set`, `stack`, `queue`, clases, punteros dinámicos ni bases de datos.

## 2. Compilación y ejecución
```bash
g++ -std=c++20 -Wall -Wextra -pedantic main.cpp estacionamiento.cpp -o campuspark
./campuspark            # Windows: campuspark.exe
```

También se puede usar `make` (incluye `Makefile`). La compilación no produce advertencias.

Para reproducir las pruebas: `bash pruebas/ejecutar_pruebas.sh` (Linux/macOS/Git Bash). Cada prueba se ejecuta con `ECO=1 ./campuspark < pruebas/entradas/PXX.txt`; la variable `ECO=1` hace que el programa repita lo que lee, para que la evidencia muestre entradas y salidas juntas.

## 3. Archivos

| Archivo | Contenido |
|---|---|
| `main.cpp` | Declaración de matrices e historial, configuración inicial y menú (`switch`). |
| `estacionamiento.h` | Constantes, invariantes documentados y prototipos. |
| `estacionamiento.cpp` | Validaciones, conversión de horas, tarifa, búsqueda, operaciones y reportes. |
| `pruebas/` | 13 entradas, sus salidas y `RESULTADOS.md` (esperado vs. obtenido). |
| `uso_IA.txt` | Declaración de uso de IA. |
| `Informe_Tecnico_CampusPark.pdf` | Informe técnico en formato APA (fuente en `informe/`). |

## 4. Diagrama del menú

```
                 ┌─────────────────────────────┐
                 │ Configuración inicial       │
                 │ pisos (2-4), plazas (3-10)  │
                 └──────────────┬──────────────┘
                                ▼
 ┌──────────────────────── MENÚ PRINCIPAL ────────────────────────┐
 │ 01 Mapa ─────────────► mostrarMapa()                           │
 │ 02 Ingreso ──────────► registrarIngreso() ─► validaciones      │
 │ 03 Salida ───────────► registrarSalida() ─► calcularTarifa()   │
 │                                            └► historial        │
 │ 04 Buscar ───────────► buscarVehiculo() ─► buscarPlacaActiva() │
 │ 05 Mantenimiento ────► administrarMantenimiento()              │
 │ 06 Ocupación ────────► mostrarOcupacion() ─► contarEstados()   │
 │ 07 Historial ────────► mostrarHistorial()                      │
 │ 08 Ranking ──────────► rankingCobros()  (burbuja estable)      │
 │ 09 Cierre ───────────► cierreDelDia()                          │
 │ 00 Terminar ─────────► fin del programa                        │
 └────────────────────────────────────────────────────────────────┘
        ▲                                              │
        └──────────── vuelve al menú ◄─────────────────┘
```

## 5. Arreglos y matrices

### Matrices de estado (`[4][10]`, se usan solo las dimensiones activas)

| Matriz | Tipo | Significado |
|---|---|---|
| `estado[p][q]` | `int` | 0 = libre · 1 = ocupada · 2 = mantenimiento |
| `placaActiva[p][q]` | `string` | Placa del vehículo (vacía si no hay vehículo) |
| `entradaMin[p][q]` | `int` | Minuto de ingreso desde las 00:00 (−1 si no hay vehículo) |

### Representación visual (escenario base: 2 pisos × 3 plazas, después del paso 2)

```
            Plaza 1  Plaza 2  Plaza 3
 Piso 1:      O        L        L        L = libre
 Piso 2:      L        L        O        O = ocupada
                                         M = mantenimiento
 estado      = { {1,0,0}, {0,0,1} }
 placaActiva = { {"ABC123","",""}, {"","","XYZ777"} }
 entradaMin  = { {480,-1,-1}, {-1,-1,495} }
```

### Historial (arreglos paralelos de 500 posiciones)

`histPlaca`, `histPiso`, `histPlaza`, `histEntrada`, `histSalida`, `histDuracion`, `histCobro`. La posición `i` de todos los arreglos describe la misma salida; `nSalidas` indica cuántas posiciones son válidas. Los registros nunca se modifican después de guardarse.

### Invariantes

- Una plaza **ocupada** tiene placa y hora de ingreso; una plaza **libre o en mantenimiento** no tiene placa activa (`""`) y su hora es −1.
- `nActivos` = número de celdas ocupadas; `nSalidas` = registros válidos del historial.
- `nSalidas + nActivos ≤ 500`: no se aceptan ingresos al alcanzar 500, pero las salidas pendientes sí se procesan.
- Una placa activa aparece en una sola celda (se busca antes de cada ingreso, sin distinguir mayúsculas).

## 6. Funciones principales

| Función | Propósito |
|---|---|
| `leerLinea`, `convertirEntero`, `validarEntero`, `leerEntero` | Lectura segura: textos, números vacíos o fuera de rango no cierran el programa. |
| `recortar`, `aMayusculas`, `esPlacaValida` | Normalización y validación de placas (5–8 alfanuméricos). |
| `horaAMinutos`, `minutosAHora` | Conversión HH:MM ↔ minutos (00:00–23:59). |
| `calcularHorasCobradas`, `calcularTarifa` | `(duración + 59) / 60`; Bs 5 la primera hora y Bs 3 cada adicional. Única implementación del cobro. |
| `inicializarEstacionamiento` | Deja todas las celdas libres, sin placa y con hora −1. |
| `buscarPlacaActiva` | Búsqueda secuencial O(pisos × plazas); la usan ingreso, salida y búsqueda. |
| `contarEnPiso`, `contarEstados` | Conteos por piso y totales. |
| `mostrarMapa` | Matriz con L/O/M, numeración y totales por piso. |
| `registrarIngreso` / `registrarSalida` | Validan y actualizan matrices, contadores e historial juntos. |
| `administrarMantenimiento` | Libre ↔ mantenimiento; rechaza celdas ocupadas. |
| `mostrarOcupacion` | Libres, ocupadas, mantenimiento, operativas, % (o N/A) y piso más ocupado (empate: menor piso). |
| `mostrarHistorial`, `rankingCobros`, `cierreDelDia` | Reportes. El ranking ordena un arreglo de índices con burbuja estable (O(n²)) y no altera el historial. |

**Orden de actualización al registrar una salida:** (1) se valida la placa y la hora, (2) se calcula la duración y el cobro, (3) se escribe el registro en el historial y se incrementa `nSalidas`, (4) se libera la celda (estado = 0, placa = "", hora = −1) y (5) se decrementa `nActivos`.

## 7. Tarifas verificadas

| Entrada | Salida | Duración | Horas | Total |
|---|---|---|---|---|
| 08:00 | 08:30 | 30 min | 1 | Bs 5 |
| 08:00 | 09:00 | 60 min | 1 | Bs 5 |
| 08:00 | 09:01 | 61 min | 2 | Bs 8 |
| 08:00 | 10:01 | 121 min | 3 | Bs 11 |

## 8. Limitaciones

- Opera un solo día y no guarda datos en archivos; al cerrar se pierde la información.
- No admite salidas después de medianoche (la salida debe ser posterior al ingreso el mismo día).
- Las dimensiones se eligen al inicio y no se pueden cambiar durante la ejecución.
- En ingreso/salida se piden todos los datos y luego se validan en orden; ante el primer error se rechaza la operación completa y se vuelve al menú.
