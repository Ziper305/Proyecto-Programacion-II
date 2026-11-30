// Heap binario máximo sobre un arreglo dinámico propio de Incidencia* (no propietario).
// Prioridad: mayor gravedad primero; en empate, menor secuenciaIngreso (más antigua).
// Invariantes:
//   - Para todo i>0: !antes(arr[i], arr[(i-1)/2])  (el padre tiene prioridad >= hijo).
//   - Solo contiene incidencias PENDIENTES, cada una una única vez.
//   - arr[i]->posHeap == i para todo i; fuera del heap posHeap == -1.
// Gracias a posHeap, cambiar prioridad o retirar un elemento cuesta O(log n).
#ifndef HEAP_PRIORIDAD_H
#define HEAP_PRIORIDAD_H

#include "Incidencia.h"

class HeapPrioridad {
public:
    HeapPrioridad();
    ~HeapPrioridad();
    HeapPrioridad(const HeapPrioridad&) = delete;
    HeapPrioridad& operator=(const HeapPrioridad&) = delete;

    bool insertar(Incidencia* inc);        // O(log n) amortizado; false si ya estaba
    Incidencia* verMaximo() const;          // O(1); nullptr si vacío
    Incidencia* extraerMaximo();            // O(log n)
    bool retirar(Incidencia* inc);          // O(log n) - p. ej. al cancelar
    bool reordenar(Incidencia* inc);        // O(log n) - tras cambiar gravedad
    int proximos(Incidencia* salida[], int k) const;  // top-k sin modificar el heap
    bool contiene(const Incidencia* inc) const;
    bool verificarInvariante() const;       // para pruebas
    int tamano() const { return cantidad; }
    bool vacio() const { return cantidad == 0; }
    int liberar();                          // vacía el arreglo (no borra incidencias)

    static bool antes(const Incidencia* a, const Incidencia* b);

private:
    Incidencia** arr;
    int cantidad;
    int capacidad;

    void crecer();
    void intercambiar(int i, int j);
    void subir(int i);
    void bajar(int i);
};

#endif
