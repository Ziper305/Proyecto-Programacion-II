# Evidencia de pruebas — CampusPark

Cada prueba tiene su entrada en `entradas/` y la salida completa de consola en `salidas/`. Se reproducen con `bash pruebas/ejecutar_pruebas.sh`. Además, todas las pruebas se ejecutaron con `-fsanitize=address,undefined` sin ningún reporte de acceso fuera de límites.

| # | Prueba | Entrada clave | Resultado esperado | Resultado obtenido | ¿Cumple? |
|---|---|---|---|---|---|
| P01 | **Escenario base** (2×3) | Pasos 1–9 de la consigna | (1,1)=O; (2,3)=O; reingreso ABC123 rechazado; (1,1) ocupada rechazada; XYZ777 30 min Bs 5; ABC123 70 min Bs 8; (1,2)=M y no admite ingreso; 0 ocupadas, 1 mant., 5 libres, 2 salidas, Bs 13, media 50 min; ranking ABC123 → XYZ777 | Exactamente lo esperado (ver `P01_escenario_base_salida.txt`) | Sí |
| P02 | Piso/plaza fuera de rango (error de entrada) | piso 0, plaza 7, piso 5, piso "x" | Rechazo con mensaje; matriz sin cambios | "Piso fuera de rango", "Plaza fuera de rango", "'x' no es un numero entero"; mapa sin cambios | Sí |
| P03 | Hora inválida (error de entrada) | 24:10, 8:00, 12:60 | Rechazo | "Hora invalida" en los tres casos | Sí |
| P04 | Placas inválidas (error de entrada) | vacía, AB-12, ABC, ABCDEFGHI, "AB 123"; luego ab12c | Rechazo de las 5 primeras; ab12c aceptada como AB12C | Coincide | Sí |
| P05 | Salidas inválidas | salida sin ingreso; salida = ingreso; salida < ingreso; búsqueda en minúsculas | Rechazos; búsqueda encuentra CAR001; salida 10:01 → 1 min, Bs 5 | Coincide | Sí |
| P06 | Mantenimiento en celda ocupada | (2,2) ocupada; (2,1) libre ↔ M | Rechazo en (2,2); (2,1) pasa a M y vuelve a L | Coincide | Sí |
| P07 | Estacionamiento lleno y ocupación N/A | 6 ingresos; luego todas las celdas en M | 100 %; ingreso extra rechazado; con 0 operativas → "N/A" y no admite ingresos | Coincide | Sí |
| P08 | Historial vacío | Historial, ranking, cierre y ocupación sin datos | Mensajes de historial vacío, media N/A, sin errores | Coincide | Sí |
| P09 | Empates | 1 vehículo por piso; cobros 5, 5, 8 | Piso más ocupado = 1 (empate → menor); ranking CCC003, AAA001, BBB002 (empate respeta orden original); piso con más salidas = 1 | Coincide | Sí |
| P10 | Repetir entradas/salidas | REP001 entra/sale 2 veces y entra a otra plaza | Historial con 2 registros (60 min Bs 5; 121 min Bs 11); mapa y contadores sincronizados | Coincide | Sí |
| P11 | Bordes de tarifa | 30, 60, 61, 121 min | Bs 5, 5, 8, 11 | Coincide | Sí |
| P12 | Configuración inválida (error de entrada) | 1, 5, abc para pisos; 2, 11 para plazas | Se vuelve a pedir hasta recibir 3 pisos × 4 plazas | Coincide | Sí |
| P13 | Regla de capacidad 500 | 499 salidas + 1 activo | Nuevo ingreso rechazado por capacidad; la salida pendiente sí se procesa (500 salidas, 0 activos) | Coincide | Sí |
