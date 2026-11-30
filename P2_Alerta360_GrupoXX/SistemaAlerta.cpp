#include "SistemaAlerta.h"
#include <iomanip>

namespace {
std::string recortar(const std::string& s) {
    size_t i = s.find_first_not_of(" \t\r\n");
    if (i == std::string::npos) return "";
    size_t f = s.find_last_not_of(" \t\r\n");
    return s.substr(i, f - i + 1);
}
std::string num(int x) { return std::to_string(x); }
}

std::string textoRuta(const Incidencia& inc) {
    if (inc.largoRuta == 0) return "(sin ruta)";
    std::string r;
    for (int i = 0; i < inc.largoRuta; i++) {
        if (i > 0) r += "->";
        r += num(inc.ruta[i]);
    }
    return r;
}

SistemaAlerta::SistemaAlerta() : contadorSecuencia(0), liberado(false) {
    mapa.cargarMapaInicial();
}

SistemaAlerta::~SistemaAlerta() {
    // Si no se llamó a liberar(), los destructores de cada miembro liberan su
    // propia memoria en orden inverso de declaración (lista al final).
}

// ---------------------------------------------------------------- 01
Resultado SistemaAlerta::registrar(int id, int tipo, const std::string& descripcion, int zona) {
    if (id <= 0) return {false, "El ID debe ser positivo."};
    if (indice.buscar(id) != nullptr) return {false, "Ya existe una incidencia con ID " + num(id) + "."};
    if (tipo < 1 || tipo > 6) return {false, "Tipo invalido (1-6)."};
    std::string d = recortar(descripcion);
    if (d.size() < 10 || d.size() > 120)
        return {false, "La descripcion debe tener de 10 a 120 caracteres (tiene " + num((int)d.size()) + ")."};
    if (zona < 1 || zona > 7) return {false, "Zona invalida: debe estar entre 1 y 7 (0 es la base)."};

    Incidencia inc;
    inc.id = id;
    inc.descripcion = d;
    inc.tipo = static_cast<TipoIncidencia>(tipo);
    inc.zona = zona;
    inc.gravedad = 0;
    inc.secuenciaIngreso = ++contadorSecuencia;
    inc.estado = EstadoIncidencia::RECIBIDA;

    Incidencia* reg = lista.insertarFinal(inc);   // único registro (propietario)
    indice.insertar(id, reg);                     // índice apunta al original
    cola.encolar(id);                             // solo el ID
    return {true, "Incidencia " + num(id) + " RECIBIDA (secuencia " + num(reg->secuenciaIngreso) +
                      ", zona " + num(zona) + " " + nombreZona(zona) + ")."};
}

// ---------------------------------------------------------------- 02
// Descarta del frente los IDs cuyo estado ya no es RECIBIDA (p. ej. CANCELADA).
Resultado SistemaAlerta::siguienteAClasificar(int& id) {
    std::string avisos;
    int frente;
    while (cola.frente(frente)) {
        Incidencia* inc = indice.buscar(frente);
        if (inc != nullptr && inc->estado == EstadoIncidencia::RECIBIDA) {
            id = frente;
            return {true, avisos};
        }
        cola.desencolar(frente);   // se ignora de forma segura, nunca entra al heap
        avisos += "Se descarta de la cola el ID " + num(frente) + " (estado " +
                  (inc ? nombreEstado(inc->estado) : std::string("inexistente")) + ").\n";
    }
    return {false, avisos + "No hay incidencias en la cola de clasificacion."};
}

Resultado SistemaAlerta::clasificarSiguiente(int gravedad) {
    int id;
    Resultado r = siguienteAClasificar(id);
    if (!r.ok) return r;
    if (gravedad < 1 || gravedad > 5)
        return {false, "Gravedad invalida (1-5). La incidencia " + num(id) + " sigue en la cola."};
    cola.desencolar(id);
    Incidencia* inc = indice.buscar(id);
    inc->gravedad = gravedad;
    inc->estado = EstadoIncidencia::PENDIENTE;
    heap.insertar(inc);
    return {true, r.mensaje + "Incidencia " + num(id) + " PENDIENTE con gravedad " + num(gravedad) + "."};
}

// ---------------------------------------------------------------- 03
Resultado SistemaAlerta::cambiarGravedad(int id, int nueva) {
    Incidencia* inc = indice.buscar(id);
    if (inc == nullptr) return {false, "No existe la incidencia " + num(id) + "."};
    if (inc->estado != EstadoIncidencia::PENDIENTE)
        return {false, "Solo se cambia la gravedad de incidencias PENDIENTES (estado actual: " +
                           nombreEstado(inc->estado) + ")."};
    if (nueva < 1 || nueva > 5) return {false, "Gravedad invalida (1-5)."};
    if (nueva == inc->gravedad) return {false, "La gravedad ya es " + num(nueva) + "; no se registra cambio."};
    int anterior = inc->gravedad;
    pila.apilar(id, anterior);
    inc->gravedad = nueva;
    heap.reordenar(inc);
    return {true, "Gravedad de " + num(id) + ": " + num(anterior) + " -> " + num(nueva) +
                      ". Apilado (" + num(id) + "," + num(anterior) + ")."};
}

// ---------------------------------------------------------------- 04
Resultado SistemaAlerta::deshacerGravedad() {
    PilaDeshacer::Entrada e;
    if (!pila.desapilar(e)) return {false, "No hay correcciones para deshacer (pila vacia)."};
    Incidencia* inc = indice.buscar(e.id);
    if (inc == nullptr || inc->estado != EstadoIncidencia::PENDIENTE) {
        return {false, "Se descarta la entrada (" + num(e.id) + "," + num(e.gravedadAnterior) +
                           "): la incidencia ya no esta PENDIENTE (" +
                           (inc ? nombreEstado(inc->estado) : std::string("inexistente")) + ")."};
    }
    int actual = inc->gravedad;
    inc->gravedad = e.gravedadAnterior;
    heap.reordenar(inc);
    return {true, "Deshecho: " + num(e.id) + " vuelve de gravedad " + num(actual) + " a " +
                      num(e.gravedadAnterior) + "."};
}

// ---------------------------------------------------------------- 05
Resultado SistemaAlerta::asignarSiguiente() {
    Incidencia* inc = heap.verMaximo();
    if (inc == nullptr) return {false, "No hay incidencias PENDIENTES (heap vacio)."};
    int ruta[NUM_ZONAS], largo = 0;
    int costo = mapa.dijkstra(0, inc->zona, ruta, largo);
    if (costo < 0) {
        return {false, "Asignacion rechazada: la zona " + num(inc->zona) + " (" + nombreZona(inc->zona) +
                           ") es inalcanzable desde la base. La incidencia " + num(inc->id) +
                           " permanece PENDIENTE."};
    }
    heap.extraerMaximo();
    inc->estado = EstadoIncidencia::ASIGNADA;
    for (int i = 0; i < largo; i++) inc->ruta[i] = ruta[i];
    inc->largoRuta = largo;
    inc->costoRuta = costo;
    return {true, "Asignada " + num(inc->id) + " (gravedad " + num(inc->gravedad) + ", zona " +
                      num(inc->zona) + "). Ruta " + textoRuta(*inc) + ", costo " + num(costo) + " min."};
}

// ---------------------------------------------------------------- 06
Resultado SistemaAlerta::resolver(int id) {
    Incidencia* inc = indice.buscar(id);
    if (inc == nullptr) return {false, "No existe la incidencia " + num(id) + "."};
    if (inc->estado != EstadoIncidencia::ASIGNADA)
        return {false, "No se puede resolver " + num(id) + ": esta " + nombreEstado(inc->estado) +
                           " (solo se resuelven ASIGNADAS)."};
    inc->estado = EstadoIncidencia::RESUELTA;
    return {true, "Incidencia " + num(id) + " RESUELTA (se conserva en el historial)."};
}

// ---------------------------------------------------------------- 07
Resultado SistemaAlerta::cancelar(int id) {
    Incidencia* inc = indice.buscar(id);
    if (inc == nullptr) return {false, "No existe la incidencia " + num(id) + "."};
    if (inc->estado == EstadoIncidencia::RECIBIDA) {
        inc->estado = EstadoIncidencia::CANCELADA;   // su ID queda en la cola y se ignorará
        return {true, "Incidencia " + num(id) + " CANCELADA (estaba RECIBIDA; se ignorara al salir de la cola)."};
    }
    if (inc->estado == EstadoIncidencia::PENDIENTE) {
        heap.retirar(inc);                            // restablece la propiedad del heap
        inc->estado = EstadoIncidencia::CANCELADA;
        return {true, "Incidencia " + num(id) + " CANCELADA y retirada del heap."};
    }
    return {false, "No se puede cancelar " + num(id) + ": esta " + nombreEstado(inc->estado) +
                       " (solo RECIBIDA o PENDIENTE)."};
}

// ---------------------------------------------------------------- consultas
const Incidencia* SistemaAlerta::buscar(int id) const { return indice.buscar(id); }

void SistemaAlerta::mostrarIncidencia(std::ostream& os, const Incidencia& inc) const {
    os << "  ID " << inc.id << " | " << nombreEstado(inc.estado) << " | tipo " << nombreTipo(inc.tipo)
       << " | zona " << inc.zona << " (" << nombreZona(inc.zona) << ") | gravedad " << inc.gravedad
       << " | sec " << inc.secuenciaIngreso << "\n    \"" << inc.descripcion << "\"";
    if (inc.largoRuta > 0) os << "\n    Ruta " << textoRuta(inc) << "  costo " << inc.costoRuta << " min";
    os << "\n";
}

void SistemaAlerta::listarAdelante(std::ostream& os) const {
    os << "  -- Lista en orden de ingreso (adelante) --\n";
    if (lista.vacia()) os << "  (vacia)\n";
    for (const ListaIncidencias::Nodo* n = lista.primero(); n != nullptr; n = n->next)
        mostrarIncidencia(os, n->dato);
}

void SistemaAlerta::listarAtras(std::ostream& os) const {
    os << "  -- Lista en orden inverso (atras) --\n";
    if (lista.vacia()) os << "  (vacia)\n";
    for (const ListaIncidencias::Nodo* n = lista.ultimo(); n != nullptr; n = n->prev)
        os << "  ID " << n->dato.id << " [" << nombreEstado(n->dato.estado) << "]\n";
}

void SistemaAlerta::indicadores(std::ostream& os) const {
    int c[5] = {0, 0, 0, 0, 0};
    for (const ListaIncidencias::Nodo* n = lista.primero(); n != nullptr; n = n->next)
        c[static_cast<int>(n->dato.estado)]++;
    os << "  -- Conteo por estado --\n";
    for (int i = 0; i < 5; i++)
        os << "  " << std::left << std::setw(10) << nombreEstado(static_cast<EstadoIncidencia>(i))
           << std::right << ": " << c[i] << "\n";
    os << "  Total: " << lista.tamano() << " | en cola: " << cola.tamano() << " | en heap: "
       << heap.tamano() << " | pila deshacer: " << pila.tamano() << "\n";
}

void SistemaAlerta::proximosHeap(std::ostream& os, int k) const {
    Incidencia* top[16];
    if (k > 16) k = 16;
    int n = heap.proximos(top, k);
    os << "  -- Proximos " << k << " del heap (sin modificarlo) --\n";
    if (n == 0) os << "  (heap vacio)\n";
    for (int i = 0; i < n; i++)
        os << "  " << (i + 1) << ". ID " << top[i]->id << "  gravedad " << top[i]->gravedad
           << "  sec " << top[i]->secuenciaIngreso << "  zona " << top[i]->zona << "\n";
}

void SistemaAlerta::diagnostico(std::ostream& os) const {
    Incidencia* orden[256];
    int n = indice.inorden(orden, 256);
    os << "  BST: " << indice.tamano() << " nodos, altura " << indice.altura() << ". Inorden:";
    for (int i = 0; i < n; i++) os << " " << orden[i]->id;
    os << "\n  Consistencia de estructuras: " << (verificarConsistencia() ? "OK" : "FALLA") << "\n";
}

// Verifica las reglas de la sección 5 de la consigna.
bool SistemaAlerta::verificarConsistencia() const {
    if (!heap.verificarInvariante()) return false;
    if (lista.tamano() != indice.tamano()) return false;
    int pendientes = 0;
    for (const ListaIncidencias::Nodo* n = lista.primero(); n != nullptr; n = n->next) {
        const Incidencia& d = n->dato;
        if (indice.buscar(d.id) != &d) return false;          // BST apunta al original
        bool enHeap = heap.contiene(&d);
        if ((d.estado == EstadoIncidencia::PENDIENTE) != enHeap) return false;
        if (d.estado == EstadoIncidencia::PENDIENTE) pendientes++;
        if (d.estado == EstadoIncidencia::RECIBIDA && d.gravedad != 0) return false;
        bool conRuta = d.largoRuta > 0;
        bool debeTener = d.estado == EstadoIncidencia::ASIGNADA || d.estado == EstadoIncidencia::RESUELTA;
        if (conRuta != debeTener) return false;
        if (n->next != nullptr && n->next->prev != n) return false;
    }
    return pendientes == heap.tamano();
}

void SistemaAlerta::liberar(std::ostream& os) {
    if (liberado) return;
    int h = heap.liberar();
    int p = pila.liberar();
    int c = cola.liberar();
    int b = indice.liberar();
    int l = lista.liberar();   // al final: los registros se borran una sola vez
    liberado = true;
    os << "  Liberacion de memoria:\n"
       << "    Heap   : " << h << " referencias retiradas (arreglo liberado en el destructor)\n"
       << "    Pila   : " << p << " nodos liberados\n"
       << "    Cola   : " << c << " nodos liberados\n"
       << "    BST    : " << b << " nodos liberados (sin borrar registros)\n"
       << "    Lista  : " << l << " nodos/registros liberados\n";
}
