#ifndef LISTAS_H
#define LISTAS_H

#include "estructuras.h"

/*
=======================
FUNCIONES DE CARTAS
=======================
*/

// CRUD - Cartas (lista simplemente enlazada)
bool agregarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
Carta* buscarCarta(Carta*& head, int idCarta);
bool modificarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
bool eliminarCarta(Carta*& head, int id);

/* 
=======================
FUNCIONES DE MAZOS
=======================
*/

// CRUD - Mazos (lista simplemente enlazada)
bool crearMazo(Mazo*& head, Jugador*& jugador, int idMazo, string nombreMazo, string tipoMazo, int idJugador);
Mazo* buscarMazo(Mazo*& head, int idMazo);
bool modificarMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador);
bool eliminarMazo(Mazo*& head, Jugador*& jugador, int idMazo);

// Cartas en Mazos (lista anidada)
int contarCartaEnMazo(Mazo*& mazo);
bool agregarCartaAMazo(Mazo*& mazo, Carta*& carta);
ListaCartas* buscarCartaEnMazo(Mazo*& mazo, Carta*& carta);
bool eliminarCartaDeMazo(Mazo*& mazo, Carta*& carta);

// Mazos de Jugadores (lista anidada)
bool agregarMazoAJugador(Jugador*& jugador, Mazo*& mazo);
MazosJugador* buscarMazoDeJugador(Jugador*& jugador, Mazo*& mazo);
bool eliminarMazoAJugador(Jugador*& jugador, Mazo*& mazo);

/* 
=======================
FUNCIONES DE JUGADORES
=======================
*/

// CRUD - Jugadores (lista doblemente enlazada ordenada)
bool agregarJugador(Jugador*& head, Jugador*& tail,  int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
Jugador* buscarJugador(Jugador*& head, int idJugador);
bool modificarJugador(Jugador*& head, int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
bool eliminarJugador(Jugador*& head, Jugador*& tail, int idJugador);

/* 
=======================
FUNCIONES DE CLANES
=======================
*/

// CRUD - Clanes (lista circular simplemente enlazada)
bool crearClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
bool modificarClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
Clan* buscarClan(Clan*& head, int idClan);
bool eliminarClan(Clan*& head, int idClan);

// Jugadores en Clanes (lista anidada)
bool agregarJugadorAClan(Clan*& clan, Jugador*& jugador);
ListaJugadores* buscarJugadorEnClan(Clan*& clan, Jugador*& jugador);
bool eliminarJugadorDeClan(Clan*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE ARENAS
=======================
*/

// CRUD - Arenas (lista simplemente enlazada)
bool agregarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);
bool modificarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);
Arena* buscarArena(Arena*& head, int idArena);
bool eliminarArena(Arena*& head, int idArena);

// Jugadores en Arenas (lista anidada)
bool agregarJugadorAArena(Arena*& clan, Jugador*& jugador);
MiembrosArena* buscarJugadorEnArena(Arena*& clan, Jugador*& jugador);
bool eliminarJugadorDeArena(Arena*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE BATALLA
=======================
*/

// CRUD - Batallas (lista circular doblemente enlazada)
bool verificarDatosBatalla(Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int coronasJ1, int coronasJ2, int idArena);
bool agregarBatalla(Batalla*& head, Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
bool modificarBatalla(Batalla*& head, Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
Batalla* buscarBatalla(Batalla*& head, int idBatalla);
bool eliminarBatalla(Batalla*& head, int idBatalla);

#endif