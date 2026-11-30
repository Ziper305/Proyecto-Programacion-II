// CampusPark - Programa principal y menú
// Compilar: g++ -std=c++20 -Wall -Wextra -pedantic main.cpp estacionamiento.cpp -o campuspark
#include <iostream>
#include "estacionamiento.h"

void mostrarMenu() {
    cout << "\n========== CAMPUSPARK ==========\n"
         << " 01 Visualizar mapa\n"
         << " 02 Registrar ingreso\n"
         << " 03 Registrar salida\n"
         << " 04 Buscar vehiculo\n"
         << " 05 Administrar mantenimiento\n"
         << " 06 Estado de ocupacion\n"
         << " 07 Historial de salidas\n"
         << " 08 Ranking de cobros\n"
         << " 09 Cierre del dia\n"
         << " 00 Terminar\n";
}

// Pide las dimensiones hasta que sean válidas. Devuelve false si la entrada termina.
bool configurar(int& pisos, int& plazas) {
    cout << "=== CONFIGURACION INICIAL ===\n";
    while (!leerEntero("Cantidad de pisos (2-4): ", 2, MAX_PISOS, pisos)) {
        if (!cin) return false;
    }
    while (!leerEntero("Plazas por piso (3-10): ", 3, MAX_PLAZAS, plazas)) {
        if (!cin) return false;
    }
    cout << "Estacionamiento configurado: " << pisos << " pisos x " << plazas << " plazas.\n";
    return true;
}

int main() {
    // Matrices de estado (tamaño máximo; se usan solo las dimensiones activas)
    int estado[MAX_PISOS][MAX_PLAZAS];
    string placaActiva[MAX_PISOS][MAX_PLAZAS];
    int entradaMin[MAX_PISOS][MAX_PLAZAS];

    // Historial con arreglos paralelos
    string histPlaca[MAX_HIST];
    int histPiso[MAX_HIST], histPlaza[MAX_HIST], histEntrada[MAX_HIST];
    int histSalida[MAX_HIST], histDuracion[MAX_HIST], histCobro[MAX_HIST];

    int pisos = 0, plazas = 0, nActivos = 0, nSalidas = 0;

    inicializarEstacionamiento(estado, placaActiva, entradaMin);
    if (!configurar(pisos, plazas)) return 0;

    bool continuar = true;
    while (continuar) {
        mostrarMenu();
        int opcion;
        if (!leerEntero("Opcion: ", 0, 9, opcion)) {
            if (!cin) break;  // fin de entrada: terminar sin error
            continue;
        }
        switch (opcion) {
            case 1: mostrarMapa(estado, pisos, plazas); break;
            case 2: registrarIngreso(estado, placaActiva, entradaMin, pisos, plazas, nActivos, nSalidas); break;
            case 3: registrarSalida(estado, placaActiva, entradaMin, pisos, plazas, nActivos,
                                    histPlaca, histPiso, histPlaza, histEntrada, histSalida,
                                    histDuracion, histCobro, nSalidas); break;
            case 4: buscarVehiculo(estado, placaActiva, entradaMin, pisos, plazas); break;
            case 5: administrarMantenimiento(estado, pisos, plazas); break;
            case 6: mostrarOcupacion(estado, pisos, plazas); break;
            case 7: mostrarHistorial(histPlaca, histPiso, histPlaza, histEntrada, histSalida,
                                     histDuracion, histCobro, nSalidas); break;
            case 8: rankingCobros(histPlaca, histPiso, histPlaza, histCobro, nSalidas); break;
            case 9: cierreDelDia(histPiso, histDuracion, histCobro, nSalidas, pisos); break;
            case 0: continuar = false; break;
        }
        if (!cin) break;
    }
    cout << "\nPrograma terminado. Vehiculos activos: " << nActivos
         << " | Salidas registradas: " << nSalidas << "\n";
    return 0;
}
