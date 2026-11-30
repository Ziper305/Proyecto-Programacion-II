#include "ListaIncidencias.h"

ListaIncidencias::~ListaIncidencias() { liberar(); }

Incidencia* ListaIncidencias::insertarFinal(const Incidencia& inc) {
    Nodo* n = new Nodo;
    n->dato = inc;
    n->prev = tail;
    n->next = nullptr;
    if (tail != nullptr) tail->next = n;   // enlace del antiguo último
    else head = n;                         // lista estaba vacía
    tail = n;
    cantidad++;
    return &n->dato;
}

Incidencia* ListaIncidencias::buscarPorRecorrido(int id) const {
    for (Nodo* n = head; n != nullptr; n = n->next) {
        if (n->dato.id == id) return &n->dato;
    }
    return nullptr;
}

int ListaIncidencias::liberar() {
    int liberados = 0;
    Nodo* n = head;
    while (n != nullptr) {
        Nodo* sig = n->next;
        delete n;
        n = sig;
        liberados++;
    }
    head = tail = nullptr;
    cantidad = 0;
    return liberados;
}
