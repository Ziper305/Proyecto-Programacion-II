// Lista doblemente enlazada: repositorio ÚNICO y PROPIETARIO de las incidencias.
// Invariantes:
//   - head->prev == nullptr, tail->next == nullptr; lista vacía <=> head == tail == nullptr.
//   - Para todo nodo n con siguiente: n->next->prev == n.
//   - tamano == cantidad de nodos; orden = orden de ingreso (secuencia creciente).
//   - Cada id aparece a lo sumo una vez (lo verifica el sistema con el BST antes de insertar).
#ifndef LISTA_INCIDENCIAS_H
#define LISTA_INCIDENCIAS_H

#include "Incidencia.h"

class ListaIncidencias {
public:
    struct Nodo {
        Incidencia dato;
        Nodo* prev = nullptr;
        Nodo* next = nullptr;
    };

    ListaIncidencias() = default;
    ~ListaIncidencias();
    ListaIncidencias(const ListaIncidencias&) = delete;            // evita double free
    ListaIncidencias& operator=(const ListaIncidencias&) = delete;

    Incidencia* insertarFinal(const Incidencia& inc);  // O(1); devuelve el registro original
    Incidencia* buscarPorRecorrido(int id) const;      // O(n)
    const Nodo* primero() const { return head; }
    const Nodo* ultimo() const { return tail; }
    int tamano() const { return cantidad; }
    bool vacia() const { return cantidad == 0; }
    int liberar();                                     // libera nodos; devuelve cuántos

private:
    Nodo* head = nullptr;
    Nodo* tail = nullptr;
    int cantidad = 0;
};

#endif
