#ifndef LOGICA_H
#define LOGICA_H
#include "estructuras.h"
#include "listas.h"
#include <string>

using namespace std;

//Cargar datos iniciales
void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos,
                          Jugador*& jugadores, Jugador*& jugadoresTail,
                          Clan*& clanes, Arena*& arenas, Batalla*& batallas);

//Estadisticas
int   calcularElixirTotal(Mazo*& mazo);
float calcularElixirPromedio(Mazo*& mazo);

//Consultas
Carta*   consultaCartaMasUtilizada(Mazo*& mazos, Carta*& cartas);
Jugador* consultaJugadorMasTrofeos(Jugador*& jugadores);
Clan*    consultaClanMasMiembros(Clan*& clanes);
Mazo*    consultaMazoMenorElixir(Mazo*& mazos);
Arena*   consultaArenaMasJugadores(Arena*& arenas);
Jugador* consultaJugadorMasBatallas(Batalla*& batallas, Jugador*& jugadores);
void     consultaBatallasPorArena(Batalla*& batallas, Jugador*& jugadores, Mazo*& mazos, int idArena);
void     consultaJugadoresPorClan(Clan*& clanes, int idClan);
void     consultaCartasLegendarias(Carta*& cartas);
void     consultaMazosPorJugador(Mazo*& mazos, Jugador*& jugadores, int idJugador);

//Reportes
void reporteListasPrincipales(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores,
                               Clan*& clanes, Arena*& arenas, Batalla*& batallas);
void reporteDetalladoJugadores(Jugador*& jugadores, Arena*& arenas, Clan*& clanes, Mazo*& mazos);
void reporteMazosConCartas(Mazo*& mazos);
void reporteClanesConMiembros(Clan*& clanes);
void reporteArenasConJugadores(Arena*& arenas);
void reporteBatallas(Batalla*& batallas, Jugador*& jugadores, Mazo*& mazos);
void reporteCartasPorElixir(Carta*& cartas);
void reporteJugadoresAlfabetico(Jugador*& jugadores);
void reporteBatallasPorJugador(Batalla*& batallas, Jugador*& jugadores);

#endif
