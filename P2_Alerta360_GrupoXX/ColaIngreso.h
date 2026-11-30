// Cola FIFO enlazada de IDs pendientes de clasificación.
// Invariantes: frente == nullptr <=> fin == nullptr <=> cantidad == 0.
// Guarda solo IDs (no posee incidencias). Un ID entra una sola vez (al registrar).
#ifndef COLA_INGRESO_H
#define COLA_INGRESO_H

class ColaIngreso {
public:
    ColaIngreso() = default;
    ~ColaIngreso();
    ColaIngreso(const ColaIngreso&) = delete;
    ColaIngreso& operator=(const ColaIngreso&) = delete;

    void encolar(int id);          // O(1)
    bool desencolar(int& id);      // O(1); false si está vacía
    bool frente(int& id) const;    // O(1)
    bool vacia() const { return primero == nullptr; }
    int tamano() const { return cantidad; }
    int liberar();

private:
    struct Nodo {
        int id;
        Nodo* next;
    };
    Nodo* primero = nullptr;
    Nodo* ultimo = nullptr;
    int cantidad = 0;
};

#endif
