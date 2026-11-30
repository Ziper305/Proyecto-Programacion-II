// Alerta360 - Modelo de dominio: Incidencia
#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>

enum class TipoIncidencia { ENERGIA = 1, RED, EQUIPO, CLIMA, INFRAESTRUCTURA, OTRO };
enum class EstadoIncidencia { RECIBIDA, PENDIENTE, ASIGNADA, RESUELTA, CANCELADA };

const int NUM_ZONAS = 8;   // nodos 0..7; 0 = base técnica

struct Incidencia {
    int id = 0;
    std::string descripcion;
    TipoIncidencia tipo = TipoIncidencia::OTRO;
    int zona = 0;                 // 1..7
    int gravedad = 0;             // 0 RECIBIDA; 1..5 una vez clasificada
    int secuenciaIngreso = 0;     // contador incremental (desempate)
    EstadoIncidencia estado = EstadoIncidencia::RECIBIDA;

    // Ruta registrada solo al asignar correctamente
    int ruta[NUM_ZONAS] = {};
    int largoRuta = 0;            // 0 = sin ruta
    int costoRuta = -1;           // -1 = sin costo

    // Posición actual en el arreglo del heap (-1 si no está en el heap).
    // La mantiene exclusivamente HeapPrioridad para cambiar prioridad en O(log n).
    int posHeap = -1;
};

std::string nombreEstado(EstadoIncidencia e);
std::string nombreTipo(TipoIncidencia t);
std::string nombreZona(int zona);

#endif
