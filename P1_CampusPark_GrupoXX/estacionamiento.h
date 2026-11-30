// CampusPark - Sistema de control de estacionamiento universitario
// Programación II - Proyecto Integrador 01
//
// Declaraciones de constantes y funciones. Solo se usan fundamentos:
// arreglos y matrices de tamaño fijo, funciones, condicionales y ciclos.
// No se usan clases, vector, punteros dinámicos ni contenedores de la STL.
#ifndef ESTACIONAMIENTO_H
#define ESTACIONAMIENTO_H

#include <string>
using namespace std;

// ---------------- Constantes del sistema ----------------
const int MAX_PISOS = 4;
const int MAX_PLAZAS = 10;
const int MAX_HIST = 500;     // capacidad del historial de salidas

const int LIBRE = 0;
const int OCUPADA = 1;
const int MANTENIMIENTO = 2;

const int TARIFA_PRIMERA_HORA = 5;  // Bs
const int TARIFA_HORA_ADICIONAL = 3; // Bs

// INVARIANTES (se mantienen en todo momento):
//  * estado[p][q] == OCUPADA  <=>  placaActiva[p][q] != "" y entradaMin[p][q] en [0,1439]
//  * estado[p][q] == LIBRE o MANTENIMIENTO  =>  placaActiva[p][q] == "" y entradaMin[p][q] == -1
//  * nActivos == cantidad de celdas OCUPADAS dentro de las dimensiones activas
//  * nSalidas == cantidad de registros válidos en el historial (0..MAX_HIST)
//  * nSalidas + nActivos <= MAX_HIST

// ---------------- Entrada / validación ----------------
bool leerLinea(const string& mensaje, string& linea);
bool convertirEntero(const string& texto, int& valor);
bool validarEntero(const string& texto, const string& campo, int minimo, int maximo, int& valor);
bool leerEntero(const string& mensaje, int minimo, int maximo, int& valor);
string aMayusculas(const string& texto);
string recortar(const string& texto);
bool esPlacaValida(const string& placa);
bool horaAMinutos(const string& hora, int& minutos);
string minutosAHora(int minutos);

// ---------------- Cálculos ----------------
int calcularHorasCobradas(int duracionMin);
int calcularTarifa(int duracionMin);

// ---------------- Estado de plazas ----------------
void inicializarEstacionamiento(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                                int entradaMin[][MAX_PLAZAS]);
bool buscarPlacaActiva(const string placaActiva[][MAX_PLAZAS], const int estado[][MAX_PLAZAS],
                       int pisos, int plazas, const string& placa, int& piso, int& plaza);
void contarEstados(const int estado[][MAX_PLAZAS], int pisos, int plazas,
                   int& libres, int& ocupadas, int& mantenimiento);
int contarEnPiso(const int estado[][MAX_PLAZAS], int piso, int plazas, int valor);

// ---------------- Operaciones del menú ----------------
void mostrarMapa(const int estado[][MAX_PLAZAS], int pisos, int plazas);
void registrarIngreso(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                      int entradaMin[][MAX_PLAZAS], int pisos, int plazas,
                      int& nActivos, int nSalidas);
void registrarSalida(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                     int entradaMin[][MAX_PLAZAS], int pisos, int plazas, int& nActivos,
                     string histPlaca[], int histPiso[], int histPlaza[], int histEntrada[],
                     int histSalida[], int histDuracion[], int histCobro[], int& nSalidas);
void buscarVehiculo(const int estado[][MAX_PLAZAS], const string placaActiva[][MAX_PLAZAS],
                    const int entradaMin[][MAX_PLAZAS], int pisos, int plazas);
void administrarMantenimiento(int estado[][MAX_PLAZAS], int pisos, int plazas);
void mostrarOcupacion(const int estado[][MAX_PLAZAS], int pisos, int plazas);
void mostrarHistorial(const string histPlaca[], const int histPiso[], const int histPlaza[],
                      const int histEntrada[], const int histSalida[], const int histDuracion[],
                      const int histCobro[], int nSalidas);
void rankingCobros(const string histPlaca[], const int histPiso[], const int histPlaza[],
                   const int histCobro[], int nSalidas);
void cierreDelDia(const int histPiso[], const int histDuracion[], const int histCobro[],
                  int nSalidas, int pisos);

#endif
