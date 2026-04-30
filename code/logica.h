#ifndef LOGICA_H
#define LOGICA_H
#include "estructuras.h"
#include "listas.h"
#include <string>

using namespace std;

// Carga de Datos Iniciales
void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos,
                          Jugador*& jugadores, Jugador*& jugadoresTail,
                          Clan*& clanes, Arena*& arenas, Batalla*& batallas);

// Estadísticas de Mazo (útiles para reportes, pero no guardadas en el registro)
int calcularElixirTotal(Mazo*& mazo);
float calcularElixirPromedio(Mazo*& mazo);

#endif
