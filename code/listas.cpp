#include <iostream>
#include "listas.h"

/*
=======================
FUNCIONES DE CARTAS
=======================
*/

// insertar nodo de carta al principio
void agregarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase){
    
    // create new node
    Carta* nuevaCarta = new Carta(idCarta, nombre, rareza, tipo, costoElixir, dannoBase, vidaBase);

    // if list is empty, set head to new node
    if (head == NULL){
        head = nuevaCarta;
        return;
    }
    
    // if list not empty
    nuevaCarta->proximo = head;
    head = nuevaCarta;
    return;
}

// busca carta por ID en la lista, si lo encuentra, retorna puntero a ella
Carta* buscarCarta(Carta*& head, int idCarta){

    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Carta* temp = head;

    while(temp != NULL){
        if (temp->idCarta == idCarta){
            return temp;  // Return the found node
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

// alter the values of a carta, idCarta will stay the same, idea is to pass anything you dont want changed again
void modificarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase){

    // if list empty
    if (head == NULL){
        return;
    }

    // look for carta
    Carta* carta = buscarCarta(head, idCarta);

    // if carta not found
    if (carta == NULL){
        return;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    carta->nombre = nombre;
    carta->rareza = rareza;
    carta->tipo = tipo;
    carta->costoElixir = costoElixir;
    carta->dannoBase = dannoBase;
    carta->vidaBase = vidaBase;

    return;
}

// delete a carta from the list
void eliminarCarta(Carta*& head, int idCarta){

    // if list empty
    if (head == NULL){
        return;
    }

    // if its not empty

    // check if we need to delete the head
    if (head->idCarta == idCarta){
        Carta* toDelete = head;
        head = toDelete->proximo;
        delete toDelete;
        return;
    }

    // if it wasnt the head, check the list
    Carta* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idCarta != idCarta){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return;
    }

    // if found
    Carta* toDelete = temp->proximo;
    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return;
}

/* 
=======================
FUNCIONES DE MAZOS
=======================
*/

// agregar un nuevo mazo, al final
void crearMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador){
    
    // create new mazo
    Mazo* nuevoMazo = new Mazo(idMazo, nombreMazo, tipoMazo, idJugador);

    // if list was empty
    if (head == NULL){
        head = nuevoMazo;
        return;
    }

    // if not empty, start going through
    Mazo* temp = head;

    while (temp->proximo != NULL){
        temp = temp->proximo;
    }

    temp->proximo = nuevoMazo;
    return;
}

// search through, if found, return it
Mazo* buscarMazo(Mazo*& head, int idMazo){

    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Mazo* temp = head;

    while(temp != NULL){
        if (temp->idMazo == idMazo){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

// change name, type or owner of a mazo
void modificarMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador){
    
    // if list empty
    if (head == NULL){
        return;
    }

    // look for mazo
    Mazo* mazo = buscarMazo(head, idMazo);

    // if carta not found
    if (mazo == NULL){
        return;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    mazo->idJugador = idJugador;
    mazo->nombreMazo = nombreMazo;
    mazo->tipoMazo = tipoMazo;

    return;
}

// delete mazo, WILL NOT DELETE IF LISTACARTAS IS NOT EMPTY
void eliminarMazo(Mazo*& head, int idMazo){

    // if list empty
    if (head == NULL){
        return;
    }

    // if its not empty

    // check if we need to delete the head
    if (head->idMazo == idMazo){
        Mazo* toDelete = head;

        if (toDelete->listaCartas != NULL){
            return;
        }

        head = toDelete->proximo;
        delete toDelete;
        return;
    }

    // if it wasnt the head, check the list
    Mazo* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idMazo != idMazo){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return;
    }

    // if found
    Mazo* toDelete = temp->proximo;

    if (toDelete->listaCartas != NULL){
        return;
    }

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return;
}

// ===

// count cartas in a mazo to make sure we dont go over 8
int contarCartaEnMazo(Mazo*& mazo){
    // if empty, we have none
    if (mazo->listaCartas == NULL){
        return 0;
    }

    // init counter and sum 1 for every iteration
    int counter = 0;

    ListaCartas* temp = mazo->listaCartas;

    while (temp != NULL){
        counter += 1;
        temp = temp->proximo;
    }

    return counter;
}

// add cards to a deck, as long as we dont have 8 or more
void agregarCartaAMazo(Mazo*& mazo, Carta*& carta){
    // create new node
    ListaCartas* newCarta = new ListaCartas(carta);

    // if empty we can add without having to check how many there are
    if (mazo->listaCartas == NULL){
        mazo->listaCartas = newCarta;
        return;
    }

    // if not empty, check how many there are, if its equal to 8, get out
    if (contarCartaEnMazo(mazo) >= 8){
        return;
    }

    // if it passed the check we can go ahead and add it
    newCarta->proximo = mazo->listaCartas;
    mazo->listaCartas = newCarta;
    return;
}

// look to see if we have a card in a deck
ListaCartas* buscarCartaEnMazo(Mazo*& mazo, Carta*& carta){

    // check if list empty
    if (mazo->listaCartas == NULL){
        return NULL;
    }

    // if list not empty
    ListaCartas* temp = mazo->listaCartas;

    while(temp != NULL){
        if (temp->carta->idCarta == carta->idCarta){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

// delete a card from a deck but not the card itself
void eliminarCartaDeMazo(Mazo*& mazo, Carta*& carta){

    // if list empty
    if (mazo->listaCartas == NULL){
        return;
    }

    // if its not empty

    // check if we need to delete the head
    if (mazo->listaCartas->carta->idCarta == carta->idCarta){
        ListaCartas* toDelete = mazo->listaCartas;
        mazo->listaCartas = toDelete->proximo;
        delete toDelete;
        return;
    }

    // if it wasnt the head, check the list
    ListaCartas* temp = mazo->listaCartas;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->carta->idCarta != carta->idCarta){
        temp = temp->proximo;
    }

    // not found in listss
    if (temp == NULL || temp->proximo == NULL){
        return;
    }

    // if found
    ListaCartas* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return;
}

// ===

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
