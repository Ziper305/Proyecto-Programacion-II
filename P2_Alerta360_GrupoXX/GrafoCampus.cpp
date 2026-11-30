#include "GrafoCampus.h"
#include <iostream>
#include <iomanip>
#include <limits>

GrafoCampus::GrafoCampus() {
    for (int i = 0; i < NUM_ZONAS; i++)
        for (int j = 0; j < NUM_ZONAS; j++)
            m[i][j] = (i == j) ? 0 : SIN_ARISTA;
}

void GrafoCampus::cargarMapaInicial() {
    const int aristas[12][3] = {
        {0, 1, 4}, {0, 2, 2}, {1, 2, 1},
        {1, 3, 5}, {2, 3, 8}, {2, 4, 10},
        {3, 4, 2}, {3, 5, 6}, {4, 5, 3},
        {4, 6, 1}, {5, 7, 4}, {6, 7, 2}};
    for (int k = 0; k < 12; k++) fijarCosto(aristas[k][0], aristas[k][1], aristas[k][2]);
}

bool GrafoCampus::existeArista(int a, int b) const {
    return nodoValido(a) && nodoValido(b) && a != b && m[a][b] != SIN_ARISTA;
}

int GrafoCampus::costo(int a, int b) const {
    if (!nodoValido(a) || !nodoValido(b)) return SIN_ARISTA;
    return m[a][b];
}

bool GrafoCampus::fijarCosto(int a, int b, int minutos) {
    if (!nodoValido(a) || !nodoValido(b) || a == b || minutos <= 0) return false;
    m[a][b] = minutos;
    m[b][a] = minutos;      // no dirigido
    return true;
}

bool GrafoCampus::cerrarVia(int a, int b) {
    if (!existeArista(a, b)) return false;
    m[a][b] = SIN_ARISTA;
    m[b][a] = SIN_ARISTA;
    return true;
}

int GrafoCampus::dijkstra(int origen, int destino, int ruta[], int& largo) const {
    largo = 0;
    if (!nodoValido(origen) || !nodoValido(destino)) return -1;
    const int INF = std::numeric_limits<int>::max();
    int dist[NUM_ZONAS], previo[NUM_ZONAS];
    bool visitado[NUM_ZONAS];
    for (int i = 0; i < NUM_ZONAS; i++) {
        dist[i] = INF;
        previo[i] = -1;
        visitado[i] = false;
    }
    dist[origen] = 0;

    for (int paso = 0; paso < NUM_ZONAS; paso++) {
        // Elegir el no visitado con menor distancia (por eso pesos >= 0).
        int u = -1;
        for (int i = 0; i < NUM_ZONAS; i++)
            if (!visitado[i] && dist[i] != INF && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1) break;            // el resto es inalcanzable
        visitado[u] = true;
        if (u == destino) break;
        for (int v = 0; v < NUM_ZONAS; v++) {
            if (v == u || m[u][v] == SIN_ARISTA || visitado[v]) continue;
            if (dist[u] + m[u][v] < dist[v]) {   // relajación
                dist[v] = dist[u] + m[u][v];
                previo[v] = u;
            }
        }
    }
    if (dist[destino] == INF) return -1;

    // Reconstrucción: se sigue 'previo' desde el destino y luego se invierte.
    int inversa[NUM_ZONAS];
    int k = 0;
    for (int v = destino; v != -1; v = previo[v]) inversa[k++] = v;
    for (int i = 0; i < k; i++) ruta[i] = inversa[k - 1 - i];
    largo = k;
    return dist[destino];
}

void GrafoCampus::mostrarConexiones() const {
    std::cout << "  Conexiones activas (no dirigidas):\n";
    int c = 0;
    for (int i = 0; i < NUM_ZONAS; i++)
        for (int j = i + 1; j < NUM_ZONAS; j++)
            if (m[i][j] != SIN_ARISTA) {
                std::cout << "    " << i << " - " << j << " : " << std::setw(2) << m[i][j]
                          << " min   (" << nombreZona(i) << " - " << nombreZona(j) << ")\n";
                c++;
            }
    if (c == 0) std::cout << "    (ninguna)\n";
}

void GrafoCampus::mostrarMatriz() const {
    std::cout << "  Matriz de adyacencia (-1 = sin via):\n      ";
    for (int j = 0; j < NUM_ZONAS; j++) std::cout << std::setw(4) << j;
    std::cout << "\n";
    for (int i = 0; i < NUM_ZONAS; i++) {
        std::cout << "    " << i << " ";
        for (int j = 0; j < NUM_ZONAS; j++) std::cout << std::setw(4) << m[i][j];
        std::cout << "\n";
    }
}
