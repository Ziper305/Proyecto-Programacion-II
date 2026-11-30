// Grafo ponderado NO dirigido de 8 zonas con matriz de adyacencia.
// Convención: costo[i][i] = 0; SIN_ARISTA (-1) = no hay vía (o vía cerrada);
// cualquier otro valor es estrictamente positivo (minutos).
// Invariante: costo[i][j] == costo[j][i] (simetría por ser no dirigido).
#ifndef GRAFO_CAMPUS_H
#define GRAFO_CAMPUS_H

#include "Incidencia.h"

const int SIN_ARISTA = -1;

class GrafoCampus {
public:
    GrafoCampus();
    void cargarMapaInicial();
    bool existeArista(int a, int b) const;
    int costo(int a, int b) const;
    bool fijarCosto(int a, int b, int minutos);   // minutos > 0; crea/actualiza vía
    bool cerrarVia(int a, int b);                 // deja SIN_ARISTA
    bool nodoValido(int n) const { return n >= 0 && n < NUM_ZONAS; }

    // Dijkstra O(V^2) desde 'origen'. Devuelve el costo mínimo a 'destino' o -1
    // si es inalcanzable. Si hay ruta, llena ruta[0..largo-1] (origen ... destino).
    int dijkstra(int origen, int destino, int ruta[], int& largo) const;

    void mostrarConexiones() const;
    void mostrarMatriz() const;

private:
    int m[NUM_ZONAS][NUM_ZONAS];
};

#endif
