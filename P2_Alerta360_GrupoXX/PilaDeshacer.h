// Pila LIFO enlazada para deshacer correcciones de gravedad.
// Cada entrada guarda (id, gravedadAnterior). No posee incidencias.
// Invariante: cima == nullptr <=> cantidad == 0.
#ifndef PILA_DESHACER_H
#define PILA_DESHACER_H

class PilaDeshacer {
public:
    struct Entrada {
        int id;
        int gravedadAnterior;
    };

    PilaDeshacer() = default;
    ~PilaDeshacer();
    PilaDeshacer(const PilaDeshacer&) = delete;
    PilaDeshacer& operator=(const PilaDeshacer&) = delete;

    void apilar(int id, int gravedadAnterior);   // O(1)
    bool desapilar(Entrada& e);                  // O(1)
    bool verCima(Entrada& e) const;              // O(1)
    bool vacia() const { return tope == nullptr; }
    int tamano() const { return cantidad; }
    int liberar();

private:
    struct Nodo {
        Entrada dato;
        Nodo* next;
    };
    Nodo* tope = nullptr;
    int cantidad = 0;
};

#endif
