# Evidencia de las 14 pruebas — Alerta360
Entradas en `entradas/`, salidas completas (con eco de lo ingresado) en `salidas/`. Reproducibles con `bash pruebas/ejecutar_pruebas.sh`. Las pruebas T01–T10 son acumulativas: cada entrada repite los pasos anteriores y luego ejecuta su caso.

| ID | Situación | Esperado | Obtenido | ¿Cumple? |
|---|---|---|---|---|
| T01 | Registrar 101 (z3), 102 (z7), 103 (z2) | RECIBIDA; en lista + BST + cola; secuencias 1, 2, 3 | Igual; cola = 3, inorden 101 102 103 | Sí |
| T02 | Clasificar con 5, 5, 3 | Heap: 101, 102, 103 | Próximos: 101 (5,s1), 102 (5,s2), 103 (3,s3) | Sí |
| T03 | 103 de 3 a 5 | Apila (103,3); 102 antes que 103 | "Apilado (103,3)"; orden 101, 102, 103 | Sí |
| T04 | Deshacer | 103 vuelve a 3, sin duplicados | Gravedad 3; consistencia OK | Sí |
| T05 | Asignar siguiente | 101, ruta 0→2→1→3, costo 8; sale del heap | Igual; heap = 102, 103 | Sí |
| T06 | Resolver 101 dos veces | 1.ª OK, 2.ª rechazada | Igual | Sí |
| T07 | Cerrar 5–7 y 6–7; asignar 102 | Inalcanzable; 102 PENDIENTE sin ruta | Rechazo; 102 PENDIENTE, sin ruta | Sí |
| T08 | Restaurar 6–7 (2); asignar 102 | 0→2→1→3→4→6→7, costo 13 | Igual | Sí |
| T09 | Registrar 104, cancelar en RECIBIDA, clasificar | Se ignora al salir de la cola; nunca entra al heap | "Se descarta de la cola el ID 104"; heap solo con 103 | Sí |
| T10 | ID inexistente, cancelar resuelta, heap vacío, pila vacía | Mensajes claros, sin corrupción | Rechazos claros; consistencia OK | Sí |
| T11 | BST: IDs 1..7 ascendentes vs 4,2,6,1,3,5,7 | Ascendente degenera (h = n); mezclado h ≈ log n | Altura 7 vs. 3 | Sí |
| T12 | Empates, cambios repetidos, mismo valor, cancelar desde heap, deshacer sobre cancelada, pila vacía | Orden por secuencia; deshacer descarta (204,3); 202 vuelve 1→5→3; pila vacía informada | Igual; consistencia OK | Sí |
| T13 | Ruta 0→0, zona 7 aislada, costos 0 / −3, vía 0–0, registros inválidos (descripción corta, zona 0/8, ID repetido/negativo, tipo 9, gravedad 9, texto) | 0 min; inalcanzable; rechazos | Igual | Sí |
| T14 | Memoria: compilación con advertencias, ASan+UBSan sobre las 13 entradas, 22 verificaciones unitarias (heap estrés 5000 ops, BST 1023 nodos, Dijkstra, liberar doble) | Sin advertencias, errores ni fugas | Sin advertencias; 13/13 limpias; 22/22 | Sí |

**Efecto del orden en el BST (T11):** con claves ordenadas cada nodo nuevo cuelga a la derecha del anterior, la altura es n y buscar cuesta O(n). Con un orden mezclado la altura es ⌈log2(n+1)⌉ y la búsqueda cuesta O(log n). En la prueba unitaria: 1023 claves → altura 1023 vs. 10.
