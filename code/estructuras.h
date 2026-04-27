#pragma once

#include <string>

using namespace std;

/*  CARTA
- Lista simple (inserción al inicio)
- Puede pertenecer a multiples mazos
*/
struct Carta{
    int idCarta;

    string nombre;
    string rareza;
    string tipo;

    int costoElixir;
    int dannoBase;
    int vidaBase;

    Carta* proximo;

    Carta(int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase){
        this->idCarta = idCarta;
        this->nombre = nombre;
        this->rareza = rareza;
        this->tipo = tipo;
        this->costoElixir = costoElixir;
        this->dannoBase = dannoBase;
        this->vidaBase = vidaBase;
        this->proximo = NULL;
    }
};

/* LISTACARTAS
- Lista simple
- Sublista para guardar cartas de un mazo
*/
struct ListaCartas{
    Carta* carta;
    ListaCartas* proximo;

    ListaCartas(Carta* carta){
        this->carta = carta;
        this->proximo = NULL;
    }
};

/* MAZO
- Lista simple (inserción al final)
- Pertenece a un jugador y se puede usar en multiples batallas
- Usa sublista ListaCartas para guardar las cartas
*/
struct Mazo{
    int idMazo;

    string nombreMazo;
    string tipoMazo;

    int idJugador;

    ListaCartas* listaCartas;

    Mazo* proximo;

    Mazo(int idMazo, string nombreMazo, string tipoMazo, int idJugador){
        this->idMazo = idMazo;
        this->nombreMazo = nombreMazo;
        this->tipoMazo = tipoMazo;
        this->idJugador = idJugador;
        this->listaCartas = NULL;
        this->proximo = NULL;
    }
};

/* MAZOSJUGADOR
- Lista simple
- Sublista para guardar los mazos de un jugador
*/
struct MazosJugador{
    Mazo* mazos;

    MazosJugador* proximo;

    MazosJugador(Mazo* mazo){
        this->mazos = mazo;
        this->proximo = NULL;
    }
};

/* JUGADOR
- Lista doble ordenada (por nombre)
- Pertenece a un clan y a una arena, tiene multiples mazos y participa en distintas batllas
*/
struct Jugador{
    int idJugador;

    string nombreUsuario;

    int nivelRey;
    int trofeos;
    int idArena;
    int idClan;

    MazosJugador* mazos;

    Jugador* proximo;
    Jugador* anterior;

    Jugador(int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan){
        this->idJugador = idJugador;
        this->nombreUsuario = nombreUsuario;
        this->nivelRey = nivelRey;
        this->trofeos = trofeos;
        this->idArena = idArena;
        this->idClan = idClan;
        this->proximo = NULL;
        this->anterior = NULL;
    }
};

/* LISTAJUDAORES
- Lista doble
- Se usa para guardar miembros de un clan
*/
struct ListaJugadores{
    Jugador* jugador;

    ListaJugadores* proximo;
    ListaJugadores* anterior;

    ListaJugadores(Jugador* jugador){
        this->jugador = jugador;
        this->anterior = NULL;
        this->proximo = NULL;
    }
};

/* CLAN
- Lista circular (inserción al final)
- Tiene una sublista para guardar sus miembros
*/
struct Clan{
    int idClan;

    string nombreClan;
    string region;

    int cantidadMiembros;
    int puntajeClan;

    ListaJugadores* jugadores;

    Clan* proximo;

    Clan(int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan){
        this->idClan = idClan;
        this->nombreClan = nombreClan;
        this->region = region;
        this->cantidadMiembros = cantidadMiembros;
        this->puntajeClan = puntajeClan;
        this->jugadores = NULL;
        this->proximo = NULL;
    }
};

/* MIEMRBOSARENA
- Lista doble
- Se usa para guardar miembros de un clan
*/
struct MiembrosArena{
    Jugador* jugador;

    MiembrosArena* proximo;

    MiembrosArena(Jugador* jugador){
        this->jugador = jugador;
        this->proximo = NULL;
    }
};

/* ARENA
- Lista simple (inserción al inicio)
- Usa sublista para agrupar los jugadores que son miembros
*/
struct Arena{
    int idArena;

    string nombreArena;
    
    int trofeosMin;
    int trofeosMax;

    MiembrosArena* jugadores;

    Arena* proximo;

    Arena(int idArena, string nombreArena, int trofeosMin, int trofeosMax){
        this->idArena = idArena;
        this->nombreArena = nombreArena;
        this->trofeosMin = trofeosMin;
        this->trofeosMax = trofeosMax;
        this->jugadores = NULL;
        this->proximo = NULL;
    }
};

/* BATALLA
- Lista doble circular (inserción al final)
- Guarda el registro de los jugadores que participaron, sus mazos fecha, duracion, etc.
*/
struct Batalla{
    int idBatalla;

    int idArena;

    int idJugador1;
    int idJugador2;

    int ganador;

    int idMazo1;
    int idMazo2;
    
    int coronasJ1;
    int coronasJ2;

    int duracion;
    string fecha;

    Batalla* proximo;
    Batalla* anterior;

    Batalla(int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int coronasJ1, int coronasJ2, int duracion, int IDArena, string fecha){
        this->idBatalla = idBatalla;
        this->idArena = IDArena;
        this->idJugador1 = idJugador1;
        this->idJugador2 = idJugador2;
        this->ganador = ganador;
        this->idMazo1 = idMazo1;
        this->idMazo2 = idMazo2;
        this->coronasJ1 = coronasJ1;
        this->coronasJ2 = coronasJ2;
        this->duracion = duracion;
        this->fecha = fecha;
        this->proximo = NULL;
        this->anterior = NULL;
    }
};