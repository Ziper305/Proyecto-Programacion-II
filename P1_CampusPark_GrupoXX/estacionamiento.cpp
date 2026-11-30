// CampusPark - Implementación de las funciones del sistema
#include "estacionamiento.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdlib>

// =====================================================================
//  ENTRADA Y VALIDACIÓN
// =====================================================================

// Muestra un mensaje y lee una línea completa. Devuelve false si se
// terminó la entrada (EOF), para que el programa no entre en bucle.
bool leerLinea(const string& mensaje, string& linea) {
    cout << mensaje;
    if (!getline(cin, linea)) {
        cout << "\n";
        return false;
    }
    // Con la variable de entorno ECO=1 se repite lo leído (útil para
    // generar evidencias de prueba con entrada redirigida desde archivo).
    if (getenv("ECO") != nullptr) cout << linea << "\n";
    return true;
}

// Quita espacios al inicio y al final.
string recortar(const string& texto) {
    int ini = 0;
    int fin = (int)texto.size() - 1;
    while (ini <= fin && isspace((unsigned char)texto[ini])) ini++;
    while (fin >= ini && isspace((unsigned char)texto[fin])) fin--;
    return texto.substr(ini, fin - ini + 1);
}

// Convierte texto a entero sin imprimir nada. Acepta signo '-' opcional.
bool convertirEntero(const string& texto, int& valor) {
    string t = recortar(texto);
    if (t.empty() || t.size() > 6) return false;
    int i = 0;
    bool negativo = false;
    if (t[0] == '-') { negativo = true; i = 1; }
    if (i >= (int)t.size()) return false;
    int numero = 0;
    for (; i < (int)t.size(); i++) {
        if (!isdigit((unsigned char)t[i])) return false;
        numero = numero * 10 + (t[i] - '0');
    }
    valor = negativo ? -numero : numero;
    return true;
}

// Valida que el texto sea un entero en [minimo, maximo]; informa el error.
bool validarEntero(const string& texto, const string& campo, int minimo, int maximo, int& valor) {
    int numero;
    if (!convertirEntero(texto, numero)) {
        cout << "  [ERROR] " << campo << ": '" << recortar(texto) << "' no es un numero entero.\n";
        return false;
    }
    if (numero < minimo || numero > maximo) {
        cout << "  [ERROR] " << campo << " fuera de rango (" << minimo << " a " << maximo << ").\n";
        return false;
    }
    valor = numero;
    return true;
}

// Lee una línea y la valida como entero en [minimo, maximo].
bool leerEntero(const string& mensaje, int minimo, int maximo, int& valor) {
    string linea;
    if (!leerLinea(mensaje, linea)) return false;
    return validarEntero(linea, "Valor", minimo, maximo, valor);
}

string aMayusculas(const string& texto) {
    string r = texto;
    for (int i = 0; i < (int)r.size(); i++) r[i] = (char)toupper((unsigned char)r[i]);
    return r;
}

// Placa válida: 5 a 8 caracteres, todos alfanuméricos.
bool esPlacaValida(const string& placa) {
    int n = (int)placa.size();
    if (n < 5 || n > 8) return false;
    for (int i = 0; i < n; i++) {
        if (!isalnum((unsigned char)placa[i])) return false;
    }
    return true;
}

// Convierte "HH:MM" (00:00 a 23:59) a minutos desde medianoche.
bool horaAMinutos(const string& hora, int& minutos) {
    string h = recortar(hora);
    if (h.size() != 5 || h[2] != ':') return false;
    if (!isdigit((unsigned char)h[0]) || !isdigit((unsigned char)h[1]) ||
        !isdigit((unsigned char)h[3]) || !isdigit((unsigned char)h[4])) return false;
    int hh = (h[0] - '0') * 10 + (h[1] - '0');
    int mm = (h[3] - '0') * 10 + (h[4] - '0');
    if (hh > 23 || mm > 59) return false;
    minutos = hh * 60 + mm;
    return true;
}

// Convierte minutos desde medianoche a "HH:MM".
string minutosAHora(int minutos) {
    int hh = minutos / 60;
    int mm = minutos % 60;
    string r = "";
    r += (char)('0' + hh / 10);
    r += (char)('0' + hh % 10);
    r += ':';
    r += (char)('0' + mm / 10);
    r += (char)('0' + mm % 10);
    return r;
}

// =====================================================================
//  CÁLCULOS DE TARIFA (única fuente de verdad para el cobro)
// =====================================================================

// Horas iniciadas: (duracion + 59) / 60 con división entera.
int calcularHorasCobradas(int duracionMin) {
    return (duracionMin + 59) / 60;
}

// Primera hora Bs 5, cada hora adicional iniciada Bs 3.
int calcularTarifa(int duracionMin) {
    int horas = calcularHorasCobradas(duracionMin);
    if (horas <= 0) return 0;
    return TARIFA_PRIMERA_HORA + (horas - 1) * TARIFA_HORA_ADICIONAL;
}

// =====================================================================
//  ESTADO DE LAS PLAZAS
// =====================================================================

void inicializarEstacionamiento(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                                int entradaMin[][MAX_PLAZAS]) {
    for (int p = 0; p < MAX_PISOS; p++) {
        for (int q = 0; q < MAX_PLAZAS; q++) {
            estado[p][q] = LIBRE;
            placaActiva[p][q] = "";
            entradaMin[p][q] = -1;
        }
    }
}

// Búsqueda secuencial O(pisos * plazas). La placa debe venir en mayúsculas.
bool buscarPlacaActiva(const string placaActiva[][MAX_PLAZAS], const int estado[][MAX_PLAZAS],
                       int pisos, int plazas, const string& placa, int& piso, int& plaza) {
    for (int p = 0; p < pisos; p++) {
        for (int q = 0; q < plazas; q++) {
            if (estado[p][q] == OCUPADA && placaActiva[p][q] == placa) {
                piso = p;
                plaza = q;
                return true;
            }
        }
    }
    return false;
}

void contarEstados(const int estado[][MAX_PLAZAS], int pisos, int plazas,
                   int& libres, int& ocupadas, int& mantenimiento) {
    libres = 0; ocupadas = 0; mantenimiento = 0;
    for (int p = 0; p < pisos; p++) {
        libres += contarEnPiso(estado, p, plazas, LIBRE);
        ocupadas += contarEnPiso(estado, p, plazas, OCUPADA);
        mantenimiento += contarEnPiso(estado, p, plazas, MANTENIMIENTO);
    }
}

int contarEnPiso(const int estado[][MAX_PLAZAS], int piso, int plazas, int valor) {
    int c = 0;
    for (int q = 0; q < plazas; q++) {
        if (estado[piso][q] == valor) c++;
    }
    return c;
}

// =====================================================================
//  OPCIONES DEL MENÚ
// =====================================================================

// 01 - Mapa por piso con L / O / M, numeración y totales.
void mostrarMapa(const int estado[][MAX_PLAZAS], int pisos, int plazas) {
    cout << "\n=== MAPA DEL ESTACIONAMIENTO ===  (L=libre  O=ocupada  M=mantenimiento)\n";
    cout << "         ";
    for (int q = 0; q < plazas; q++) cout << setw(4) << (q + 1);
    cout << "\n";
    for (int p = 0; p < pisos; p++) {
        cout << " Piso " << (p + 1) << ": ";
        for (int q = 0; q < plazas; q++) {
            char c = 'L';
            if (estado[p][q] == OCUPADA) c = 'O';
            else if (estado[p][q] == MANTENIMIENTO) c = 'M';
            cout << "   " << c;
        }
        cout << "   | L=" << contarEnPiso(estado, p, plazas, LIBRE)
             << " O=" << contarEnPiso(estado, p, plazas, OCUPADA)
             << " M=" << contarEnPiso(estado, p, plazas, MANTENIMIENTO) << "\n";
    }
}

// 02 - Registrar ingreso con todas las validaciones.
void registrarIngreso(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                      int entradaMin[][MAX_PLAZAS], int pisos, int plazas,
                      int& nActivos, int nSalidas) {
    cout << "\n--- REGISTRAR INGRESO ---\n";
    // Se leen todos los datos primero y luego se validan en orden.
    string placa, txtPiso, txtPlaza, hora;
    if (!leerLinea("Placa: ", placa)) return;
    if (!leerLinea("Piso (1-" + to_string(pisos) + "): ", txtPiso)) return;
    if (!leerLinea("Plaza (1-" + to_string(plazas) + "): ", txtPlaza)) return;
    if (!leerLinea("Hora de ingreso (HH:MM): ", hora)) return;

    if (nSalidas + nActivos >= MAX_HIST) {
        cout << "  [RECHAZADO] Capacidad de registros alcanzada (" << MAX_HIST
             << "). Solo se pueden procesar salidas.\n";
        return;
    }
    placa = aMayusculas(recortar(placa));
    if (!esPlacaValida(placa)) {
        cout << "  [ERROR] Placa invalida: debe tener 5 a 8 caracteres alfanumericos.\n";
        return;
    }
    int pAux, qAux;
    if (buscarPlacaActiva(placaActiva, estado, pisos, plazas, placa, pAux, qAux)) {
        cout << "  [RECHAZADO] La placa " << placa << " ya esta activa en piso " << (pAux + 1)
             << ", plaza " << (qAux + 1) << ". Matriz sin cambios.\n";
        return;
    }
    int piso, plaza, minutos;
    if (!validarEntero(txtPiso, "Piso", 1, pisos, piso)) return;
    if (!validarEntero(txtPlaza, "Plaza", 1, plazas, plaza)) return;
    if (!horaAMinutos(hora, minutos)) {
        cout << "  [ERROR] Hora invalida. Use HH:MM entre 00:00 y 23:59.\n";
        return;
    }
    piso--; plaza--;  // índices internos desde 0
    if (estado[piso][plaza] == OCUPADA) {
        cout << "  [RECHAZADO] La plaza (" << (piso + 1) << "," << (plaza + 1) << ") esta ocupada.\n";
        return;
    }
    if (estado[piso][plaza] == MANTENIMIENTO) {
        cout << "  [RECHAZADO] La plaza (" << (piso + 1) << "," << (plaza + 1) << ") esta en mantenimiento.\n";
        return;
    }
    // Se actualizan juntas las tres matrices para mantener el invariante.
    estado[piso][plaza] = OCUPADA;
    placaActiva[piso][plaza] = placa;
    entradaMin[piso][plaza] = minutos;
    nActivos++;
    cout << "  [OK] " << placa << " ingreso al piso " << (piso + 1) << ", plaza " << (plaza + 1)
         << " a las " << minutosAHora(minutos) << ".\n";
}

// 03 - Registrar salida: calcula cobro, libera plaza y agrega al historial.
void registrarSalida(int estado[][MAX_PLAZAS], string placaActiva[][MAX_PLAZAS],
                     int entradaMin[][MAX_PLAZAS], int pisos, int plazas, int& nActivos,
                     string histPlaca[], int histPiso[], int histPlaza[], int histEntrada[],
                     int histSalida[], int histDuracion[], int histCobro[], int& nSalidas) {
    cout << "\n--- REGISTRAR SALIDA ---\n";
    string placa, hora;
    if (!leerLinea("Placa: ", placa)) return;
    if (!leerLinea("Hora de salida (HH:MM): ", hora)) return;
    placa = aMayusculas(recortar(placa));
    if (!esPlacaValida(placa)) {
        cout << "  [ERROR] Placa invalida.\n";
        return;
    }
    int p, q;
    if (!buscarPlacaActiva(placaActiva, estado, pisos, plazas, placa, p, q)) {
        cout << "  [RECHAZADO] No hay un vehiculo activo con placa " << placa << " (salida sin ingreso previo).\n";
        return;
    }
    int salida;
    if (!horaAMinutos(hora, salida)) {
        cout << "  [ERROR] Hora invalida. Use HH:MM entre 00:00 y 23:59.\n";
        return;
    }
    int entrada = entradaMin[p][q];
    if (salida <= entrada) {
        cout << "  [RECHAZADO] La salida (" << minutosAHora(salida)
             << ") debe ser posterior al ingreso (" << minutosAHora(entrada) << ").\n";
        return;
    }
    if (nSalidas >= MAX_HIST) {  // no debería ocurrir por la regla de capacidad
        cout << "  [ERROR] Historial lleno.\n";
        return;
    }
    int duracion = salida - entrada;
    int horas = calcularHorasCobradas(duracion);
    int cobro = calcularTarifa(duracion);

    // Orden de actualización: 1) historial, 2) matrices, 3) contadores.
    histPlaca[nSalidas] = placa;
    histPiso[nSalidas] = p;
    histPlaza[nSalidas] = q;
    histEntrada[nSalidas] = entrada;
    histSalida[nSalidas] = salida;
    histDuracion[nSalidas] = duracion;
    histCobro[nSalidas] = cobro;
    nSalidas++;

    estado[p][q] = LIBRE;
    placaActiva[p][q] = "";
    entradaMin[p][q] = -1;
    nActivos--;

    cout << "  [OK] Salida de " << placa << " (piso " << (p + 1) << ", plaza " << (q + 1) << ")\n";
    cout << "       Ingreso " << minutosAHora(entrada) << "  Salida " << minutosAHora(salida)
         << "  Duracion " << duracion << " min\n";
    cout << "       Horas cobradas: " << horas << "  -> Total: Bs " << cobro << "\n";
}

// 04 - Buscar vehículo activo.
void buscarVehiculo(const int estado[][MAX_PLAZAS], const string placaActiva[][MAX_PLAZAS],
                    const int entradaMin[][MAX_PLAZAS], int pisos, int plazas) {
    cout << "\n--- BUSCAR VEHICULO ---\n";
    string placa;
    if (!leerLinea("Placa: ", placa)) return;
    placa = aMayusculas(recortar(placa));
    int p, q;
    if (esPlacaValida(placa) && buscarPlacaActiva(placaActiva, estado, pisos, plazas, placa, p, q)) {
        cout << "  " << placa << " -> piso " << (p + 1) << ", plaza " << (q + 1)
             << ", ingreso " << minutosAHora(entradaMin[p][q]) << "\n";
    } else {
        cout << "  No existe un vehiculo activo con placa '" << placa << "'.\n";
    }
}

// 05 - Cambiar libre <-> mantenimiento; nunca sobre una plaza ocupada.
void administrarMantenimiento(int estado[][MAX_PLAZAS], int pisos, int plazas) {
    cout << "\n--- ADMINISTRAR MANTENIMIENTO ---\n";
    string txtPiso, txtPlaza;
    if (!leerLinea("Piso (1-" + to_string(pisos) + "): ", txtPiso)) return;
    if (!leerLinea("Plaza (1-" + to_string(plazas) + "): ", txtPlaza)) return;
    int piso, plaza;
    if (!validarEntero(txtPiso, "Piso", 1, pisos, piso)) return;
    if (!validarEntero(txtPlaza, "Plaza", 1, plazas, plaza)) return;
    piso--; plaza--;
    if (estado[piso][plaza] == OCUPADA) {
        cout << "  [RECHAZADO] La plaza (" << (piso + 1) << "," << (plaza + 1)
             << ") esta ocupada; no se puede cambiar.\n";
    } else if (estado[piso][plaza] == LIBRE) {
        estado[piso][plaza] = MANTENIMIENTO;
        cout << "  [OK] Plaza (" << (piso + 1) << "," << (plaza + 1) << ") en MANTENIMIENTO.\n";
    } else {
        estado[piso][plaza] = LIBRE;
        cout << "  [OK] Plaza (" << (piso + 1) << "," << (plaza + 1) << ") vuelve a estar LIBRE.\n";
    }
}

// 06 - Indicadores de ocupación y piso más ocupado (empate: menor piso).
void mostrarOcupacion(const int estado[][MAX_PLAZAS], int pisos, int plazas) {
    int libres, ocupadas, mant;
    contarEstados(estado, pisos, plazas, libres, ocupadas, mant);
    int total = pisos * plazas;
    int operativas = total - mant;
    cout << "\n--- ESTADO DE OCUPACION ---\n";
    cout << "  Plazas totales : " << total << "\n";
    cout << "  Libres         : " << libres << "\n";
    cout << "  Ocupadas       : " << ocupadas << "\n";
    cout << "  Mantenimiento  : " << mant << "\n";
    cout << "  Operativas     : " << operativas << "\n";
    cout << "  Ocupacion      : ";
    if (operativas == 0) cout << "N/A\n";
    else cout << fixed << setprecision(2) << (ocupadas * 100.0 / operativas) << " %\n";

    int mejorPiso = 0;
    int mejorCant = contarEnPiso(estado, 0, plazas, OCUPADA);
    for (int p = 1; p < pisos; p++) {
        int c = contarEnPiso(estado, p, plazas, OCUPADA);
        if (c > mejorCant) {  // estrictamente mayor: en empate gana el menor piso
            mejorCant = c;
            mejorPiso = p;
        }
    }
    cout << "  Piso mas ocupado: " << (mejorPiso + 1) << " (" << mejorCant << " ocupadas)\n";
}

// 07 - Historial completo en orden de registro.
void mostrarHistorial(const string histPlaca[], const int histPiso[], const int histPlaza[],
                      const int histEntrada[], const int histSalida[], const int histDuracion[],
                      const int histCobro[], int nSalidas) {
    cout << "\n--- HISTORIAL DE SALIDAS ---\n";
    if (nSalidas == 0) {
        cout << "  Historial vacio.\n";
        return;
    }
    cout << "  #   Placa     Piso Plaza Ingreso Salida  Min  Bs\n";
    for (int i = 0; i < nSalidas; i++) {
        cout << "  " << left << setw(4) << (i + 1) << setw(10) << histPlaca[i] << right
             << setw(4) << (histPiso[i] + 1) << setw(6) << (histPlaza[i] + 1)
             << "  " << minutosAHora(histEntrada[i]) << "  " << minutosAHora(histSalida[i])
             << setw(5) << histDuracion[i] << setw(4) << histCobro[i] << "\n";
    }
}

// 08 - Top 5 por cobro. Se ordena un arreglo de índices con BURBUJA, que es
// estable (solo intercambia si el siguiente es estrictamente mayor), por lo
// que en empate se respeta el orden original. El historial no se modifica.
// Costo: O(n^2) comparaciones.
void rankingCobros(const string histPlaca[], const int histPiso[], const int histPlaza[],
                   const int histCobro[], int nSalidas) {
    cout << "\n--- RANKING DE COBROS (Top 5) ---\n";
    if (nSalidas == 0) {
        cout << "  Historial vacio: no hay cobros para ordenar.\n";
        return;
    }
    int idx[MAX_HIST];
    for (int i = 0; i < nSalidas; i++) idx[i] = i;
    for (int pasada = 0; pasada < nSalidas - 1; pasada++) {
        for (int j = 0; j < nSalidas - 1 - pasada; j++) {
            if (histCobro[idx[j + 1]] > histCobro[idx[j]]) {
                int tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    }
    int limite = nSalidas < 5 ? nSalidas : 5;
    for (int k = 0; k < limite; k++) {
        int i = idx[k];
        cout << "  " << (k + 1) << ". " << left << setw(10) << histPlaca[i] << right
             << " piso " << (histPiso[i] + 1) << " plaza " << (histPlaza[i] + 1)
             << "  Bs " << histCobro[i] << "\n";
    }
}

// 09 - Cierre del día.
void cierreDelDia(const int histPiso[], const int histDuracion[], const int histCobro[],
                  int nSalidas, int pisos) {
    cout << "\n--- CIERRE DEL DIA ---\n";
    if (nSalidas == 0) {
        cout << "  Total recaudado : Bs 0\n";
        cout << "  Salidas         : 0\n";
        cout << "  Duracion media  : N/A (historial vacio)\n";
        cout << "  Piso con mas salidas: N/A\n";
        return;
    }
    int total = 0, sumaDur = 0;
    int salidasPorPiso[MAX_PISOS] = {0, 0, 0, 0};
    for (int i = 0; i < nSalidas; i++) {
        total += histCobro[i];
        sumaDur += histDuracion[i];
        salidasPorPiso[histPiso[i]]++;
    }
    int mejor = 0;
    for (int p = 1; p < pisos; p++) {
        if (salidasPorPiso[p] > salidasPorPiso[mejor]) mejor = p;  // empate: menor piso
    }
    cout << "  Total recaudado : Bs " << total << "\n";
    cout << "  Salidas         : " << nSalidas << "\n";
    cout << "  Duracion media  : " << fixed << setprecision(1) << (sumaDur * 1.0 / nSalidas) << " min\n";
    cout << "  Piso con mas salidas: " << (mejor + 1) << " (" << salidasPorPiso[mejor] << " salidas)\n";
}
