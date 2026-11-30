#include "Menu.h"
#include <iostream>
#include <cstdlib>
#include <cctype>

using std::cout;

bool Menu::leerLinea(const std::string& prompt, std::string& linea) {
    cout << prompt;
    if (!std::getline(std::cin, linea)) { cout << "\n"; return false; }
    if (std::getenv("ECO") != nullptr) cout << linea << "\n";   // eco para evidencias
    return true;
}

// Acepta solo enteros (con signo opcional). Texto inválido -> false sin abortar.
bool Menu::leerEntero(const std::string& prompt, int& valor) {
    std::string s;
    if (!leerLinea(prompt, s)) return false;
    size_t i = s.find_first_not_of(" \t\r");
    size_t f = s.find_last_not_of(" \t\r");
    if (i == std::string::npos) { cout << "  [ERROR] Valor vacio.\n"; return false; }
    s = s.substr(i, f - i + 1);
    size_t k = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (k == s.size() || s.size() > 9) { cout << "  [ERROR] Numero invalido.\n"; return false; }
    for (size_t j = k; j < s.size(); j++)
        if (!std::isdigit((unsigned char)s[j])) { cout << "  [ERROR] '" << s << "' no es un entero.\n"; return false; }
    valor = std::stoi(s);
    return true;
}

void Menu::imprimir(const Resultado& r) {
    cout << (r.ok ? "  [OK] " : "  [RECHAZADO] ") << r.mensaje << "\n";
}

void Menu::opRegistrar() {
    std::string sId, sTipo, desc, sZona;
    cout << "\n--- 01 REGISTRAR INCIDENCIA ---\n";
    if (!leerLinea("ID (entero positivo): ", sId)) return;
    if (!leerLinea("Tipo (1 Energia, 2 Red, 3 Equipo, 4 Clima, 5 Infraestructura, 6 Otro): ", sTipo)) return;
    if (!leerLinea("Descripcion (10-120 caracteres): ", desc)) return;
    if (!leerLinea("Zona (1-7): ", sZona)) return;
    auto aEntero = [](const std::string& t, int& v) {
        try { size_t p; v = std::stoi(t, &p); return t.find_first_not_of(" \t\r", p) == std::string::npos; }
        catch (...) { return false; }
    };
    int id, tipo, zona;
    if (!aEntero(sId, id)) { cout << "  [RECHAZADO] ID no numerico.\n"; return; }
    if (!aEntero(sTipo, tipo)) { cout << "  [RECHAZADO] Tipo no numerico.\n"; return; }
    if (!aEntero(sZona, zona)) { cout << "  [RECHAZADO] Zona no numerica.\n"; return; }
    imprimir(sistema.registrar(id, tipo, desc, zona));
}

void Menu::opClasificar() {
    cout << "\n--- 02 CLASIFICAR SIGUIENTE ---\n";
    int id;
    Resultado r = sistema.siguienteAClasificar(id);
    if (!r.mensaje.empty() && r.ok) cout << "  " << r.mensaje;
    if (!r.ok) { imprimir(r); return; }
    sistema.mostrarIncidencia(cout, *sistema.buscar(id));
    int g;
    if (!leerEntero("Gravedad (1-5, 5 = mas urgente): ", g)) {
        cout << "  [RECHAZADO] La incidencia " << id << " sigue en la cola.\n";
        return;
    }
    imprimir(sistema.clasificarSiguiente(g));
}

void Menu::opCambiarGravedad() {
    cout << "\n--- 03 CAMBIAR GRAVEDAD ---\n";
    int id, g;
    if (!leerEntero("ID: ", id)) return;
    if (!leerEntero("Nueva gravedad (1-5): ", g)) return;
    imprimir(sistema.cambiarGravedad(id, g));
}

void Menu::opBuscar() {
    cout << "\n--- 08 BUSCAR POR ID (BST) ---\n";
    int id;
    if (!leerEntero("ID: ", id)) return;
    const Incidencia* inc = sistema.buscar(id);
    if (inc == nullptr) cout << "  [RECHAZADO] No existe la incidencia " << id << ".\n";
    else sistema.mostrarIncidencia(cout, *inc);
}

void Menu::opResolverOCancelar(bool resolver) {
    cout << (resolver ? "\n--- 06 RESOLVER ---\n" : "\n--- 07 CANCELAR ---\n");
    int id;
    if (!leerEntero("ID: ", id)) return;
    imprimir(resolver ? sistema.resolver(id) : sistema.cancelar(id));
}

void Menu::opListados() {
    cout << "\n--- 09 LISTADOS E INDICADORES ---\n";
    sistema.listarAdelante(cout);
    sistema.listarAtras(cout);
    sistema.indicadores(cout);
    sistema.proximosHeap(cout, 5);
}

void Menu::opRutas() {
    GrafoCampus& g = sistema.grafo();
    cout << "\n--- 10 GESTIONAR RUTAS ---\n"
         << "  1 Mostrar conexiones y matriz\n  2 Modificar costo de una via existente\n"
         << "  3 Cerrar via\n  4 Restaurar/crear via\n  5 Consultar ruta minima desde la base\n";
    int op;
    if (!leerEntero("Opcion: ", op)) return;
    int a, b, c;
    switch (op) {
        case 1: g.mostrarConexiones(); g.mostrarMatriz(); break;
        case 2:
            if (!leerEntero("Nodo A (0-7): ", a) || !leerEntero("Nodo B (0-7): ", b) ||
                !leerEntero("Nuevo costo (>0): ", c)) return;
            if (!g.existeArista(a, b)) cout << "  [RECHAZADO] No existe via abierta " << a << "-" << b << ".\n";
            else if (!g.fijarCosto(a, b, c)) cout << "  [RECHAZADO] El costo debe ser positivo.\n";
            else cout << "  [OK] Via " << a << "-" << b << " ahora cuesta " << c << " min.\n";
            break;
        case 3:
            if (!leerEntero("Nodo A (0-7): ", a) || !leerEntero("Nodo B (0-7): ", b)) return;
            if (g.cerrarVia(a, b)) cout << "  [OK] Via " << a << "-" << b << " cerrada.\n";
            else cout << "  [RECHAZADO] No existe via abierta " << a << "-" << b << ".\n";
            break;
        case 4:
            if (!leerEntero("Nodo A (0-7): ", a) || !leerEntero("Nodo B (0-7): ", b) ||
                !leerEntero("Costo (>0): ", c)) return;
            if (g.existeArista(a, b)) cout << "  [RECHAZADO] La via ya esta abierta; use la opcion 2.\n";
            else if (!g.fijarCosto(a, b, c)) cout << "  [RECHAZADO] Nodos invalidos o costo no positivo.\n";
            else cout << "  [OK] Via " << a << "-" << b << " restaurada con " << c << " min.\n";
            break;
        case 5: {
            if (!leerEntero("Zona destino (0-7): ", a)) return;
            int ruta[NUM_ZONAS], largo;
            int costo = g.dijkstra(0, a, ruta, largo);
            if (costo < 0) { cout << "  Zona " << a << " inalcanzable o invalida.\n"; break; }
            cout << "  Ruta minima 0 -> " << a << ": ";
            for (int i = 0; i < largo; i++) cout << (i ? "->" : "") << ruta[i];
            cout << "  costo " << costo << " min\n";
            break;
        }
        default: cout << "  [RECHAZADO] Opcion invalida.\n";
    }
}

void Menu::ejecutar() {
    while (true) {
        cout << "\n=============== ALERTA360 ===============\n"
             << " 01 Registrar           02 Clasificar siguiente\n"
             << " 03 Cambiar gravedad    04 Deshacer gravedad\n"
             << " 05 Asignar siguiente   06 Resolver\n"
             << " 07 Cancelar            08 Buscar por ID\n"
             << " 09 Listados            10 Gestionar rutas\n"
             << " 11 Diagnostico (BST / invariantes)\n"
             << " 00 Salir\n";
        int op;
        if (!leerEntero("Opcion: ", op)) {
            if (!std::cin) break;   // EOF: salir liberando memoria
            continue;
        }
        switch (op) {
            case 1: opRegistrar(); break;
            case 2: opClasificar(); break;
            case 3: opCambiarGravedad(); break;
            case 4: cout << "\n--- 04 DESHACER GRAVEDAD ---\n"; imprimir(sistema.deshacerGravedad()); break;
            case 5: cout << "\n--- 05 ASIGNAR SIGUIENTE ---\n"; imprimir(sistema.asignarSiguiente()); break;
            case 6: opResolverOCancelar(true); break;
            case 7: opResolverOCancelar(false); break;
            case 8: opBuscar(); break;
            case 9: opListados(); break;
            case 10: opRutas(); break;
            case 11: cout << "\n--- 11 DIAGNOSTICO ---\n"; sistema.diagnostico(cout); break;
            case 0:
                cout << "\n--- 00 SALIR ---\n";
                sistema.liberar(cout);
                return;
            default: cout << "  [RECHAZADO] Opcion invalida.\n";
        }
        if (!std::cin) break;
    }
    cout << "\n  Fin de entrada.\n";
    sistema.liberar(cout);
}
