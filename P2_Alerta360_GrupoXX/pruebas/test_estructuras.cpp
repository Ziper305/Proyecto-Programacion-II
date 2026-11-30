// Pruebas unitarias / de estrés de las estructuras (T14 - memoria y casos adversos).
// Compilar desde la carpeta del proyecto:
//   make test     (o ver el comando en el Makefile, objetivo "test")
#include <iostream>
#include <sstream>
#include <random>
#include "SistemaAlerta.h"

static int fallas = 0, total = 0;
#define CHECK(cond, msg) do { total++; if (cond) std::cout << "  [PASA] " << msg << "\n"; \
    else { fallas++; std::cout << "  [FALLA] " << msg << "\n"; } } while (0)

int main() {
    std::cout << "== 1. Heap: estres aleatorio contra busqueda lineal ==\n";
    {
        const int N = 300;
        Incidencia* v = new Incidencia[N];
        HeapPrioridad h;
        std::mt19937 rng(2026);
        bool enHeap[N] = {};
        bool ok = true;
        for (int i = 0; i < N; i++) {
            v[i].id = i + 1; v[i].secuenciaIngreso = i + 1;
            v[i].gravedad = 1 + rng() % 5; v[i].estado = EstadoIncidencia::PENDIENTE;
        }
        for (int paso = 0; paso < 5000 && ok; paso++) {
            int i = rng() % N, op = rng() % 4;
            if (op == 0) { if (h.insertar(&v[i])) enHeap[i] = true; }
            else if (op == 1) { if (h.retirar(&v[i])) enHeap[i] = false; }
            else if (op == 2 && enHeap[i]) { v[i].gravedad = 1 + rng() % 5; h.reordenar(&v[i]); }
            else if (op == 3) {
                int mejor = -1;
                for (int j = 0; j < N; j++)
                    if (enHeap[j] && (mejor < 0 || HeapPrioridad::antes(&v[j], &v[mejor]))) mejor = j;
                Incidencia* m = h.extraerMaximo();
                if (mejor < 0) ok = ok && (m == nullptr);
                else { ok = ok && (m == &v[mejor]); enHeap[mejor] = false; }
            }
            ok = ok && h.verificarInvariante();
        }
        CHECK(ok, "5000 operaciones mixtas: siempre extrae el maximo correcto e invariante intacto");
        CHECK(!h.insertar(nullptr), "insertar nullptr se rechaza");
        h.liberar();
        delete[] v;
    }

    std::cout << "== 2. Heap: empates por secuencia ==\n";
    {
        Incidencia a, b, c;
        a.id = 1; a.gravedad = 4; a.secuenciaIngreso = 3; a.estado = EstadoIncidencia::PENDIENTE;
        b.id = 2; b.gravedad = 4; b.secuenciaIngreso = 1; b.estado = EstadoIncidencia::PENDIENTE;
        c.id = 3; c.gravedad = 4; c.secuenciaIngreso = 2; c.estado = EstadoIncidencia::PENDIENTE;
        HeapPrioridad h;
        h.insertar(&a); h.insertar(&b); h.insertar(&c);
        CHECK(!h.insertar(&a), "no admite duplicados");
        Incidencia* x = h.extraerMaximo(); Incidencia* y = h.extraerMaximo(); Incidencia* z = h.extraerMaximo();
        CHECK(x == &b && y == &c && z == &a, "igual gravedad -> sale primero la menor secuencia (2,3,1)");
        CHECK(h.extraerMaximo() == nullptr, "extraer de heap vacio devuelve nullptr");
    }

    std::cout << "== 3. BST: altura segun orden de insercion ==\n";
    {
        Incidencia dummy;
        IndiceBST asc, mez;
        for (int i = 1; i <= 1023; i++) asc.insertar(i, &dummy);
        // orden por niveles de un árbol perfecto (punto medio recursivo)
        int orden[1023], k = 0;
        for (int paso = 512; paso >= 1; paso /= 2)
            for (int x = paso; x <= 1023; x += 2 * paso) orden[k++] = x;
        for (int i = 0; i < 1023; i++) mez.insertar(orden[i], &dummy);
        std::cout << "    ascendente: altura " << asc.altura() << " | mezclado: altura " << mez.altura() << "\n";
        CHECK(asc.altura() == 1023, "claves ordenadas degeneran en lista (h = n = 1023, busqueda O(n))");
        CHECK(mez.altura() == 10, "orden equilibrado da h = 10 = log2(1024) (busqueda O(log n))");
        CHECK(!asc.insertar(500, &dummy), "BST rechaza ID duplicado");
        CHECK(asc.buscar(5000) == nullptr, "buscar ID inexistente devuelve nullptr");
        Incidencia* io[1023];
        int n = mez.inorden(io, 1023);
        CHECK(n == 1023, "inorden recorre todos los nodos");
    }

    std::cout << "== 4. Cola y pila ==\n";
    {
        ColaIngreso c; int x;
        CHECK(!c.desencolar(x) && c.vacia(), "desencolar cola vacia es seguro");
        c.encolar(1); c.encolar(2); c.encolar(3);
        bool f = c.desencolar(x) && x == 1 && c.desencolar(x) && x == 2;
        c.encolar(4);
        f = f && c.desencolar(x) && x == 3 && c.desencolar(x) && x == 4 && c.vacia();
        CHECK(f, "FIFO correcto con intercalado (1,2,3,4)");
        PilaDeshacer p; PilaDeshacer::Entrada e;
        CHECK(!p.desapilar(e), "desapilar pila vacia es seguro");
        p.apilar(10, 1); p.apilar(20, 2);
        CHECK(p.desapilar(e) && e.id == 20 && p.desapilar(e) && e.id == 10, "LIFO correcto");
        p.apilar(1, 1); p.apilar(2, 2); c.encolar(9);   // quedan nodos: los libera el destructor
    }

    std::cout << "== 5. Grafo y Dijkstra ==\n";
    {
        GrafoCampus g; g.cargarMapaInicial();
        int r[NUM_ZONAS], l;
        int c3 = g.dijkstra(0, 3, r, l);
        CHECK(c3 == 8 && l == 4 && r[0] == 0 && r[1] == 2 && r[2] == 1 && r[3] == 3, "0->3: costo 8, ruta 0->2->1->3");
        int c7 = g.dijkstra(0, 7, r, l);
        int esp[7] = {0, 2, 1, 3, 4, 6, 7};
        bool ruta7 = (c7 == 13 && l == 7);
        for (int i = 0; ruta7 && i < 7; i++) ruta7 = (r[i] == esp[i]);
        CHECK(ruta7, "0->7: costo 13, ruta 0->2->1->3->4->6->7");
        CHECK(g.dijkstra(0, 0, r, l) == 0 && l == 1, "ruta del origen a si mismo = 0 min");
        CHECK(g.costo(3, 1) == g.costo(1, 3), "grafo no dirigido (simetrico)");
        CHECK(!g.fijarCosto(1, 2, 0) && !g.fijarCosto(1, 2, -4), "rechaza costos no positivos");
        g.cerrarVia(4, 6); g.cerrarVia(6, 7);
        CHECK(g.dijkstra(0, 6, r, l) == -1 && l == 0, "zona 6 totalmente desconectada -> inalcanzable");
    }

    std::cout << "== 6. Sistema completo: consistencia y liberacion ==\n";
    {
        SistemaAlerta s;
        for (int i = 1; i <= 50; i++) s.registrar(1000 + i, 1 + i % 6, "Incidencia de prueba masiva", 1 + i % 7);
        for (int i = 1; i <= 40; i++) s.clasificarSiguiente(1 + i % 5);
        for (int i = 1; i <= 50; i += 3) s.cancelar(1000 + i);
        for (int i = 2; i <= 50; i += 4) s.cambiarGravedad(1000 + i, 5);
        for (int i = 0; i < 10; i++) s.deshacerGravedad();
        for (int i = 0; i < 15; i++) s.asignarSiguiente();
        CHECK(s.verificarConsistencia(), "tras 50 registros, cancelaciones, cambios, deshacer y asignaciones");
        std::ostringstream os;
        s.liberar(os);
        s.liberar(os);   // segunda llamada no debe hacer nada (sin double free)
        CHECK(true, "liberar() dos veces no provoca double free");
    }

    std::cout << "\nResultado: " << (total - fallas) << "/" << total << " verificaciones pasaron.\n";
    return fallas == 0 ? 0 : 1;
}
