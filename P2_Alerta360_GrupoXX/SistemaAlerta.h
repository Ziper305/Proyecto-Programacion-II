// Coordinador del dominio: mantiene consistentes todas las estructuras.
//
// PROPIEDAD DE LA MEMORIA
//   ListaIncidencias  -> POSEE los registros Incidencia (único lugar con new/delete de registros).
//   IndiceBST         -> posee sus nodos; apunta (no propietario) al registro de la lista.
//   HeapPrioridad     -> posee su arreglo; guarda punteros no propietarios a registros.
//   ColaIngreso       -> posee sus nodos; guarda solo IDs.
//   PilaDeshacer      -> posee sus nodos; guarda (id, gravedadAnterior).
//   GrafoCampus       -> matriz fija, sin memoria dinámica.
// Orden de liberación: heap -> pila -> cola -> BST -> lista (los registros se borran al final).
#ifndef SISTEMA_ALERTA_H
#define SISTEMA_ALERTA_H

#include <string>
#include <ostream>
#include "Incidencia.h"
#include "ListaIncidencias.h"
#include "ColaIngreso.h"
#include "IndiceBST.h"
#include "HeapPrioridad.h"
#include "PilaDeshacer.h"
#include "GrafoCampus.h"

struct Resultado {
    bool ok;
    std::string mensaje;
};

class SistemaAlerta {
public:
    SistemaAlerta();
    ~SistemaAlerta();
    SistemaAlerta(const SistemaAlerta&) = delete;
    SistemaAlerta& operator=(const SistemaAlerta&) = delete;

    // Operaciones del flujo
    Resultado registrar(int id, int tipo, const std::string& descripcion, int zona);
    Resultado siguienteAClasificar(int& id);           // descarta canceladas al frente
    Resultado clasificarSiguiente(int gravedad);
    Resultado cambiarGravedad(int id, int nuevaGravedad);
    Resultado deshacerGravedad();
    Resultado asignarSiguiente();
    Resultado resolver(int id);
    Resultado cancelar(int id);

    // Consultas (no modifican estado)
    const Incidencia* buscar(int id) const;
    void mostrarIncidencia(std::ostream& os, const Incidencia& inc) const;
    void listarAdelante(std::ostream& os) const;
    void listarAtras(std::ostream& os) const;
    void indicadores(std::ostream& os) const;
    void proximosHeap(std::ostream& os, int k) const;
    void diagnostico(std::ostream& os) const;           // tamaños, altura BST, invariantes
    bool verificarConsistencia() const;

    GrafoCampus& grafo() { return mapa; }
    const GrafoCampus& grafo() const { return mapa; }

    void liberar(std::ostream& os);

private:
    // El orden de declaración importa: los miembros se destruyen en orden inverso,
    // así el heap/pila/cola/BST se destruyen antes que la lista propietaria.
    ListaIncidencias lista;
    IndiceBST indice;
    ColaIngreso cola;
    HeapPrioridad heap;
    PilaDeshacer pila;
    GrafoCampus mapa;
    int contadorSecuencia;
    bool liberado;
};

std::string textoRuta(const Incidencia& inc);

#endif
