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
void agregarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
Carta* buscarCarta(Carta*& head, int idCarta);
void modificarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase);
void eliminarCarta(Carta*& head, int id);

/* 
=======================
FUNCIONES DE MAZOS
=======================
*/

// CRUD de nodo en "Mazo"
// Crear mazos
void crearMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador);
Mazo* buscarMazo(Mazo*& head, int idMazo);
void modificarMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador);
void eliminarMazo(Mazo*& head, int idMazo);

// CRUD de nodo en "ListaCartas"
// Agregar cartas a un mazo
int contarCartaEnMazo(Mazo*& mazo);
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
void agregarJugador(Jugador*& head, Jugador*& tail,  int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
Jugador* buscarJugador(Jugador*& head, int idJugador);
void modificarJugador(Jugador*& head, int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan);
void eliminarJugador(Jugador*& head, Jugador*& tail, int idJugador);

/* 
=======================
FUNCIONES DE CLANES
=======================
*/

// CRUD de nodo en "Clan"
// Crear clanes
void crearClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
void modificarClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan);
Clan* buscarClan(Clan*& head, int idClan);
void eliminarClan(Clan*& head, int idClan);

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
void agregarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);
void modificarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax);
Arena* buscarArena(Arena*& head, int idArena);
void eliminarArena(Arena*& head, int idArena);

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

void agregarBatalla(Batalla*& head, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
void modificarBatalla(Batalla*& head, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha);
Batalla* buscarBatalla(Batalla*& head, int idBatalla);
void eliminarBatalla(Batalla*& head, int idBatalla);

#endif