#include "IndiceBST.h"

IndiceBST::~IndiceBST() { liberar(); }

bool IndiceBST::insertar(int id, Incidencia* registro) {
    Nodo** enlace = &raiz;              // puntero al enlace que se modificará
    while (*enlace != nullptr) {
        if (id == (*enlace)->id) return false;
        enlace = (id < (*enlace)->id) ? &(*enlace)->izq : &(*enlace)->der;
    }
    *enlace = new Nodo{id, registro, nullptr, nullptr};
    cantidad++;
    return true;
}

Incidencia* IndiceBST::buscar(int id) const {
    Nodo* n = raiz;
    while (n != nullptr) {
        if (id == n->id) return n->registro;
        n = (id < n->id) ? n->izq : n->der;
    }
    return nullptr;
}

int IndiceBST::alturaRec(const Nodo* n) {
    if (n == nullptr) return 0;
    int a = alturaRec(n->izq);
    int b = alturaRec(n->der);
    return 1 + (a > b ? a : b);
}

int IndiceBST::altura() const { return alturaRec(raiz); }

void IndiceBST::inordenRec(const Nodo* n, Incidencia* salida[], int maximo, int& k) {
    if (n == nullptr || k >= maximo) return;
    inordenRec(n->izq, salida, maximo, k);
    if (k < maximo) salida[k++] = n->registro;
    inordenRec(n->der, salida, maximo, k);
}

int IndiceBST::inorden(Incidencia* salida[], int maximo) const {
    int k = 0;
    inordenRec(raiz, salida, maximo, k);
    return k;
}

// Postorden: primero hijos, luego el nodo. No se toca n->registro.
int IndiceBST::liberarRec(Nodo* n) {
    if (n == nullptr) return 0;
    int c = liberarRec(n->izq) + liberarRec(n->der);
    delete n;
    return c + 1;
}

int IndiceBST::liberar() {
    int c = liberarRec(raiz);
    raiz = nullptr;
    cantidad = 0;
    return c;
}
