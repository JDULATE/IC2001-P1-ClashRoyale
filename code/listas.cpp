#include <iostream>
#include "listas.h"

/*
=======================
FUNCIONES DE CARTAS
=======================
*/

void agregarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);

Carta* buscarCarta(Carta*& head, int idCarta);

void modificarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);

void eliminarCarta(Carta*& head, int id);

/* 
=======================
FUNCIONES DE MAZOS
=======================
*/

void crearMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador);

Mazo* buscarMazo(Mazo*& head, int idMazo);

void modificarMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador);

void eliminarMazo(Mazo*& head, int idMazo);

void agregarCartaAMazo(Mazo*& mazo, Carta*& carta);

ListaCartas* buscarCartaEnMazo(Mazo*& mazo, Carta*& carta);

void eliminarCartaDeMazo(Mazo*& mazo, Carta*& carta);

void agregarMazoAJugador(Jugador*& jugador, Mazo*& mazo);

MazosJugador* buscarMazoDeJugador(Jugador*& jugador, Mazo*& mazo);

void eliminarMazoAJugador(Jugador*& jugador, Mazo*& mazo);

/* 
=======================
FUNCIONES DE JUGADORES
=======================
*/

void agregarJugador(Jugador*& head, int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);

Jugador* buscarJugador(Jugador*& head, int idJugador);

void modificarJugador(Jugador*& head, int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);

void eliminarJugador(Jugador*& head, int idJugador);

/* 
=======================
FUNCIONES DE CLANES
=======================
*/

void crearClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);

void modificarClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);

Clan* buscarClan(Clan*& head, int idClan);

void eliminarClan(Clan*& head, int idClan);

void agregarJugadorAClan(Clan*& clan, Jugador*& jugador);

ListaJugadores* buscarJugadorEnClan(Clan*& clan, Jugador*& jugador);

void eliminarJugadorDeClan(Clan*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE ARENAS
=======================
*/

void agregarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);

void modificarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);

Arena* buscarArena(Arena*& head, int idArena);

void eliminarArena(Arena*& head, int idArena);

void agregarJugadorAArena(Arena*& clan, Jugador*& jugador);

MiembrosArena* buscarJugadorEnArena(Arena*& clan, Jugador*& jugador);

void eliminarJugadorDeArena(Arena*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE BATALLA
=======================
*/

void agregarBatalla(Batalla*& head, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);

void modificarBatalla(Batalla*& head, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);

Batalla* buscarBatalla(Batalla*& head, int idBatalla);

void eliminarBatalla(Batalla*& head, int idBatalla);
