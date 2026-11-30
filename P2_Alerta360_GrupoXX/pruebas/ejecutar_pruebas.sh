#!/bin/bash
# Compila y ejecuta las 14 pruebas; guarda las salidas en pruebas/salidas/.
# Uso (desde la carpeta del proyecto): bash pruebas/ejecutar_pruebas.sh
cd "$(dirname "$0")/.."
g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360 || exit 1
for f in pruebas/entradas/*.txt; do
  n=$(basename "$f" .txt)
  ECO=1 ./alerta360 < "$f" > "pruebas/salidas/${n}_salida.txt"
  echo "OK $n"
done
# T14: memoria. Versión con AddressSanitizer + UBSan sobre todas las entradas
# y pruebas unitarias de estrés.
LIB="Incidencia.cpp ListaIncidencias.cpp ColaIngreso.cpp IndiceBST.cpp HeapPrioridad.cpp PilaDeshacer.cpp GrafoCampus.cpp SistemaAlerta.cpp"
OUT=pruebas/salidas/T14_memoria_sanitizer_salida.txt
{
  echo "== Compilacion con advertencias activas (debe estar vacia) =="
  g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360 2>&1
  echo "(fin de advertencias)"
  echo
  echo "== AddressSanitizer + UBSan sobre las 13 entradas del menu =="
  g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined *.cpp -o alerta360_asan
  for f in pruebas/entradas/*.txt; do
    if ./alerta360_asan < "$f" > /dev/null 2> /tmp/asan_err.txt && [ ! -s /tmp/asan_err.txt ]; then
      echo "  $(basename $f): sin errores ni fugas de memoria"
    else
      echo "  $(basename $f): REPORTE DEL SANITIZADOR"; cat /tmp/asan_err.txt
    fi
  done
  echo
  echo "== Pruebas unitarias de estructuras (con sanitizadores) =="
  g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -I. pruebas/test_estructuras.cpp $LIB -o test_estructuras
  ./test_estructuras 2>&1
} > "$OUT"
rm -f alerta360_asan test_estructuras
echo "OK T14_memoria_sanitizer"
