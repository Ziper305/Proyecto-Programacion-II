#include "HeapPrioridad.h"

HeapPrioridad::HeapPrioridad() : arr(new Incidencia*[8]), cantidad(0), capacidad(8) {}

HeapPrioridad::~HeapPrioridad() {
    liberar();
    delete[] arr;
}

bool HeapPrioridad::antes(const Incidencia* a, const Incidencia* b) {
    if (a->gravedad != b->gravedad) return a->gravedad > b->gravedad;
    return a->secuenciaIngreso < b->secuenciaIngreso;
}

void HeapPrioridad::crecer() {
    int nueva = capacidad * 2;
    Incidencia** nuevo = new Incidencia*[nueva];
    for (int i = 0; i < cantidad; i++) nuevo[i] = arr[i];
    delete[] arr;
    arr = nuevo;
    capacidad = nueva;
}

void HeapPrioridad::intercambiar(int i, int j) {
    Incidencia* t = arr[i];
    arr[i] = arr[j];
    arr[j] = t;
    arr[i]->posHeap = i;
    arr[j]->posHeap = j;
}

void HeapPrioridad::subir(int i) {
    while (i > 0) {
        int padre = (i - 1) / 2;
        if (!antes(arr[i], arr[padre])) break;
        intercambiar(i, padre);
        i = padre;
    }
}

void HeapPrioridad::bajar(int i) {
    while (true) {
        int mejor = i;
        int izq = 2 * i + 1, der = 2 * i + 2;
        if (izq < cantidad && antes(arr[izq], arr[mejor])) mejor = izq;
        if (der < cantidad && antes(arr[der], arr[mejor])) mejor = der;
        if (mejor == i) break;
        intercambiar(i, mejor);
        i = mejor;
    }
}

bool HeapPrioridad::contiene(const Incidencia* inc) const {
    return inc != nullptr && inc->posHeap >= 0 && inc->posHeap < cantidad && arr[inc->posHeap] == inc;
}

bool HeapPrioridad::insertar(Incidencia* inc) {
    if (inc == nullptr || contiene(inc)) return false;   // sin duplicados
    if (cantidad == capacidad) crecer();
    arr[cantidad] = inc;
    inc->posHeap = cantidad;
    cantidad++;
    subir(cantidad - 1);
    return true;
}

Incidencia* HeapPrioridad::verMaximo() const {
    return cantidad == 0 ? nullptr : arr[0];
}

Incidencia* HeapPrioridad::extraerMaximo() {
    if (cantidad == 0) return nullptr;
    Incidencia* max = arr[0];
    retirar(max);
    return max;
}

// Retira un elemento cualquiera: se reemplaza por el último y se restablece
// la propiedad subiendo o bajando según corresponda.
bool HeapPrioridad::retirar(Incidencia* inc) {
    if (!contiene(inc)) return false;
    int i = inc->posHeap;
    int ult = cantidad - 1;
    if (i != ult) intercambiar(i, ult);
    cantidad--;
    inc->posHeap = -1;
    if (i < cantidad) {
        Incidencia* movido = arr[i];   // el antiguo último ocupa la posición i
        subir(i);
        bajar(movido->posHeap);
    }
    return true;
}

bool HeapPrioridad::reordenar(Incidencia* inc) {
    if (!contiene(inc)) return false;
    int i = inc->posHeap;
    subir(i);
    bajar(inc->posHeap);
    return true;
}

// Copia el arreglo a uno temporal y extrae k veces de esa copia. El heap real
// y los posHeap de las incidencias no se modifican. O(n + k log n).
int HeapPrioridad::proximos(Incidencia* salida[], int k) const {
    int n = cantidad;
    Incidencia** tmp = new Incidencia*[n > 0 ? n : 1];
    for (int i = 0; i < n; i++) tmp[i] = arr[i];
    int obtenidos = 0;
    while (obtenidos < k && n > 0) {
        salida[obtenidos++] = tmp[0];
        tmp[0] = tmp[n - 1];
        n--;
        int i = 0;
        while (true) {
            int mejor = i, izq = 2 * i + 1, der = 2 * i + 2;
            if (izq < n && antes(tmp[izq], tmp[mejor])) mejor = izq;
            if (der < n && antes(tmp[der], tmp[mejor])) mejor = der;
            if (mejor == i) break;
            Incidencia* t = tmp[i]; tmp[i] = tmp[mejor]; tmp[mejor] = t;
            i = mejor;
        }
    }
    delete[] tmp;
    return obtenidos;
}

bool HeapPrioridad::verificarInvariante() const {
    for (int i = 0; i < cantidad; i++) {
        if (arr[i]->posHeap != i) return false;
        if (arr[i]->estado != EstadoIncidencia::PENDIENTE) return false;
        if (i > 0 && antes(arr[i], arr[(i - 1) / 2])) return false;
        for (int j = i + 1; j < cantidad; j++)
            if (arr[j] == arr[i]) return false;   // sin duplicados
    }
    return true;
}

int HeapPrioridad::liberar() {
    int c = cantidad;
    for (int i = 0; i < cantidad; i++) arr[i]->posHeap = -1;
    cantidad = 0;
    return c;
}
