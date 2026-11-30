#include "Incidencia.h"

std::string nombreEstado(EstadoIncidencia e) {
    switch (e) {
        case EstadoIncidencia::RECIBIDA:  return "RECIBIDA";
        case EstadoIncidencia::PENDIENTE: return "PENDIENTE";
        case EstadoIncidencia::ASIGNADA:  return "ASIGNADA";
        case EstadoIncidencia::RESUELTA:  return "RESUELTA";
        case EstadoIncidencia::CANCELADA: return "CANCELADA";
    }
    return "?";
}

std::string nombreTipo(TipoIncidencia t) {
    switch (t) {
        case TipoIncidencia::ENERGIA:         return "Energia";
        case TipoIncidencia::RED:             return "Red";
        case TipoIncidencia::EQUIPO:          return "Equipo";
        case TipoIncidencia::CLIMA:           return "Clima";
        case TipoIncidencia::INFRAESTRUCTURA: return "Infraestructura";
        case TipoIncidencia::OTRO:            return "Otro";
    }
    return "?";
}

std::string nombreZona(int zona) {
    static const char* nombres[NUM_ZONAS] = {
        "Central de soporte", "Biblioteca", "Laboratorios", "Coliseo",
        "Residencias", "Cafeteria", "Centro de salud", "Estadio"};
    if (zona < 0 || zona >= NUM_ZONAS) return "?";
    return nombres[zona];
}
