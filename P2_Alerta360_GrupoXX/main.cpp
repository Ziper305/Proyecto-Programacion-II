// Alerta360 - Centro inteligente de incidencias técnicas de campus
// Programación II - Proyecto Integrador 02
// Compilar: g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360
#include "SistemaAlerta.h"
#include "Menu.h"

int main() {
    SistemaAlerta sistema;   // sin variables globales mutables
    Menu menu(sistema);
    menu.ejecutar();
    return 0;
}
