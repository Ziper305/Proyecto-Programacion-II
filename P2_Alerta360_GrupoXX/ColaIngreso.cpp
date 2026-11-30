#include "ColaIngreso.h"

ColaIngreso::~ColaIngreso() { liberar(); }

void ColaIngreso::encolar(int id) {
    Nodo* n = new Nodo{id, nullptr};
    if (ultimo != nullptr) ultimo->next = n;
    else primero = n;
    ultimo = n;
    cantidad++;
}

bool ColaIngreso::desencolar(int& id) {
    if (primero == nullptr) return false;
    Nodo* n = primero;
    id = n->id;
    primero = n->next;
    if (primero == nullptr) ultimo = nullptr;
    delete n;
    cantidad--;
    return true;
}

bool ColaIngreso::frente(int& id) const {
    if (primero == nullptr) return false;
    id = primero->id;
    return true;
}

int ColaIngreso::liberar() {
    int c = 0;
    int basura;
    while (desencolar(basura)) c++;
    return c;
}
