#!/bin/bash
# Ejecuta todas las pruebas y guarda las salidas en pruebas/salidas/
# Uso (desde la carpeta del proyecto): bash pruebas/ejecutar_pruebas.sh
cd "$(dirname "$0")/.."
g++ -std=c++20 -Wall -Wextra -pedantic main.cpp estacionamiento.cpp -o campuspark || exit 1
for f in pruebas/entradas/*.txt; do
  n=$(basename "$f" .txt)
  ECO=1 ./campuspark < "$f" > "pruebas/salidas/${n}_salida.txt"
  echo "OK $n"
done
