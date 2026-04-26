#ifndef LISTAS_H
#define LISTAS_H

#include "estructuras.h"

/*
=======================
FUNCIONES DE CARTAS
=======================
*/

// CRUD de nodo en lista "Cartas"
// Crear cartas
void agregarCarta(int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
Carta* buscarCarta(int idCarta);
void modificarCarta(int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
void eliminarCarta(int id);

/* 
=======================
FUNCIONES DE MAZOS
=======================
*/

// CRUD de nodo en "Mazo"
// Crear mazos
void crearMazo(int idMazo, string nombreMazo, string tipoMazo, int idJugador);
Mazo* buscarMazo(int idMazo);
void modificarMazo(int idMazo, string nombreMazo, string tipoMazo, int idJugador);
void eliminarMazo(int idMazo);

// CRUD de nodo en "ListaCartas"
// Agregar cartas a un mazo
void agregarCartaAMazo(Mazo*& mazo, Carta*& carta);
ListaCartas* buscarCartaEnMazo(Mazo*& mazo, Carta*& carta);
void eliminarCartaDeMazo(Mazo*& mazo, Carta*& carta);

// CRUD de nodo en "MazosJugador"
// Asignarle mazos a jugadores
void agregarMazoAJugador(Jugador*& jugador, Mazo*& mazo);
MazosJugador* buscarMazoDeJugador(Jugador*& jugador, Mazo*& mazo);
void eliminarMazoAJugador(Jugador*& jugador, Mazo*& mazo);

/* 
=======================
FUNCIONES DE JUGADORES
=======================
*/

// CRUD de nodo en "Jugador"
// Crear jugadores
void agregarJugador(int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
Jugador* buscarJugador(int idJugador);
void modificarJugador(int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
void eliminarJugador(int idJugador);

/* 
=======================
FUNCIONES DE CLANES
=======================
*/

// CRUD de nodo en "Clan"
// Crear clanes
void crearClan(int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
void modificarClan(int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
Clan* buscarClan(int idClan);
void eliminarClan(int idClan);

// CRUD de nodo en ListaJugadores
// Aregar jugadores a un clan
void agregarJugadorAClan(Clan*& clan, Jugador*& jugador);
ListaJugadores* buscarJugadorEnClan(Clan*& clan, Jugador*& jugador);
void eliminarJugadorDeClan(Clan*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE ARENAS
=======================
*/

// CRUD de nodo en Arena
// Crear arenas
void agregarArena(int idArena, string nombreArena, int trofeosMin, int trofeosMax);
void modificarArena(int idArena, string nombreArena, int trofeosMin, int trofeosMax);
Arena* buscarArena(int idArena);
void eliminarArena(int idArena);

// CRUD de nodo en MiembrosArena
// Agregar jugadores a arenas
void agregarJugadorAArena(Arena*& clan, Jugador*& jugador);
MiembrosArena* buscarJugadorEnArena(Arena*& clan, Jugador*& jugador);
void eliminarJugadorDeArena(Arena*& clan, Jugador*& jugador);

/* 
=======================
FUNCIONES DE BATALLA
=======================
*/

void agregarBatalla(int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
void modificarBatalla(int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
Batalla* buscarBatalla(int idBatalla);
void eliminarBatalla(int idBatalla);

#endif