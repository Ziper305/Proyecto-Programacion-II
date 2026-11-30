#include "PilaDeshacer.h"

PilaDeshacer::~PilaDeshacer() { liberar(); }

void PilaDeshacer::apilar(int id, int gravedadAnterior) {
    tope = new Nodo{{id, gravedadAnterior}, tope};
    cantidad++;
}

bool PilaDeshacer::desapilar(Entrada& e) {
    if (tope == nullptr) return false;
    Nodo* n = tope;
    e = n->dato;
    tope = n->next;
    delete n;
    cantidad--;
    return true;
}

bool PilaDeshacer::verCima(Entrada& e) const {
    if (tope == nullptr) return false;
    e = tope->dato;
    return true;
}

int PilaDeshacer::liberar() {
    int c = 0;
    Entrada e;
    while (desapilar(e)) c++;
    return c;
}
