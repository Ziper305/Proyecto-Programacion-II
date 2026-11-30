// Árbol binario de búsqueda por ID: índice NO propietario.
// Cada nodo guarda la clave y un puntero al registro original que vive en
// ListaIncidencias. El BST libera SOLO sus propios nodos, nunca la Incidencia
// apuntada (así se evita el double free).
// Invariante: para todo nodo x, claves del subárbol izq < x->id < claves del subárbol der.
// Complejidad: insertar/buscar O(h). h = O(log n) si está equilibrado, pero en el
// peor caso (claves insertadas en orden) el árbol degenera en lista y h = n -> O(n).
#ifndef INDICE_BST_H
#define INDICE_BST_H

#include "Incidencia.h"

class IndiceBST {
public:
    IndiceBST() = default;
    ~IndiceBST();
    IndiceBST(const IndiceBST&) = delete;
    IndiceBST& operator=(const IndiceBST&) = delete;

    bool insertar(int id, Incidencia* registro);   // false si el id ya existe
    Incidencia* buscar(int id) const;              // nullptr si no existe
    int inorden(Incidencia* salida[], int maximo) const;  // ids ascendentes
    int altura() const;
    int tamano() const { return cantidad; }
    int liberar();

private:
    struct Nodo {
        int id;
        Incidencia* registro;   // referencia no propietaria
        Nodo* izq;
        Nodo* der;
    };
    Nodo* raiz = nullptr;
    int cantidad = 0;

    static int alturaRec(const Nodo* n);
    static void inordenRec(const Nodo* n, Incidencia* salida[], int maximo, int& k);
    static int liberarRec(Nodo* n);
};

#endif
