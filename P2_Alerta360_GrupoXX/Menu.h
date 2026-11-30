// Capa de interfaz de consola: lectura validada y despacho de opciones.
#ifndef MENU_H
#define MENU_H

#include <string>
#include "SistemaAlerta.h"

class Menu {
public:
    explicit Menu(SistemaAlerta& s) : sistema(s) {}
    void ejecutar();

private:
    SistemaAlerta& sistema;

    bool leerLinea(const std::string& prompt, std::string& linea);
    bool leerEntero(const std::string& prompt, int& valor);
    void imprimir(const Resultado& r);

    void opRegistrar();
    void opClasificar();
    void opCambiarGravedad();
    void opBuscar();
    void opResolverOCancelar(bool resolver);
    void opListados();
    void opRutas();
};

#endif
