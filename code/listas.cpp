#include <iostream>
#include "listas.h"

/*
=======================
FUNCIONES DE CARTAS
=======================
*/

/// @brief Busca una carta por su ID en la lista
/// @param head Puntero al inicio de la lista
/// @param idCarta ID de la carta a buscar
/// @return Puntero a la carta encontrada o NULL si no se encuentra
Carta* buscarCarta(Carta*& head, int idCarta){

    // Verificar que ID sea valido
    if (idCarta < 0){
        return NULL;
    }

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

/// @brief Agrega una nueva carta a la lista
/// @param head Puntero al inicio de la lista
/// @param idCarta ID de la carta a agregar
/// @param nombre Nombre de la carta
/// @param rareza Rareza de la carta
/// @param tipo Tipo de la carta
/// @param costoElixir Costo de elixir de la carta
/// @param dannoBase Daño base de la carta
/// @param vidaBase Vida base de la carta
/// @param costoElixir Cantidad de elixir que cuesta la carta
/// @param dannoBase Daño base de la carta
/// @param vidaBase Vida base de la carta
/// @return true si se agrega correctamente, false si hay un error
bool agregarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase){

    // Check if data is valid
    if (idCarta < 0 || nombre == "" || rareza == "" || tipo == "" || costoElixir <= 0 || dannoBase <= 0 || vidaBase <= 0){
        return false;
    }

    // Verificar si ID es unico
    if (buscarCarta(head, idCarta) != NULL){
        return false;
    }

    // create new node
    Carta* nuevaCarta = new Carta(idCarta, nombre, rareza, tipo, costoElixir, dannoBase, vidaBase);

    // if list is empty, set head to new node
    if (head == NULL){
        head = nuevaCarta;
        return true;
    }

    // if list not empty
    nuevaCarta->proximo = head;
    head = nuevaCarta;
    return true;
}

/// @brief Cambia los valores de una carta
/// @param head Puntero al inicio de la lista
/// @param idCarta ID de la carta a modificar
/// @param nombre Nuevo nombre de la carta
/// @param rareza Nueva rareza de la carta
/// @param tipo Nuevo tipo de la carta
/// @param costoElixir Nuevo costo de elixir
/// @param dannoBase Nuevo daño base
/// @param vidaBase Nueva vida base
/// @return true si se modifica correctamente, false si hay un error
bool modificarCarta(Carta*& head, int idCarta, string nombre, string rareza, string tipo, int costoElixir, int dannoBase, int vidaBase){

    // Check if data is valid
    if (idCarta < 0 || nombre == "" || rareza == "" || tipo == "" || costoElixir <= 0 || dannoBase <= 0 || vidaBase <= 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // look for carta
    Carta* carta = buscarCarta(head, idCarta);

    // if carta not found
    if (carta == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    carta->nombre = nombre;
    carta->rareza = rareza;
    carta->tipo = tipo;
    carta->costoElixir = costoElixir;
    carta->dannoBase = dannoBase;
    carta->vidaBase = vidaBase;

    return true;
}

/// @brief Elimina una carta de la lista
/// @param head Puntero al inicio de la lista
/// @param idCarta ID de la carta a eliminar
/// @return true si se elimina correctamente, false si hay un error
bool eliminarCarta(Carta*& head, int idCarta){

    // check if ID is valid
    if (idCarta < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (head->idCarta == idCarta){
        Carta* toDelete = head;
        head = toDelete->proximo;
        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Carta* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idCarta != idCarta){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    Carta* toDelete = temp->proximo;
    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return true;
}

/*
=======================
FUNCIONES DE MAZOS
=======================
*/

/// @brief [DO NOT USE] Agrega un mazo a un jugador
/// @param jugador Referencia al jugador
/// @param mazo Referencia al mazo a agregar
/// @return true si se agrega correctamente, false si hay un error
bool agregarMazoAJugador(Jugador*& jugador, Mazo*& mazo){

    MazosJugador* nuevoMazo = new MazosJugador(mazo);

    if (jugador->mazos == NULL){
        jugador->mazos = nuevoMazo;
        return true;
    }

    nuevoMazo->proximo = jugador->mazos;
    jugador->mazos = nuevoMazo;
    return true;
}

/// @brief [DO NOT USE] Busca un mazo de un jugador
/// @param jugador Referencia al jugador
/// @param mazo Referencia al mazo a buscar
/// @return Puntero al nodo del mazo del jugador o NULL si no existe
MazosJugador* buscarMazoDeJugador(Jugador*& jugador, Mazo*& mazo){

    // check if list empty
    if (jugador->mazos == NULL){
        return NULL;
    }

    // if list not empty
    MazosJugador* temp = jugador->mazos;

    while(temp != NULL){
        if (temp->mazos->idMazo == mazo->idMazo){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

/// @brief [DO NOT USE] Elimina un mazo de un jugador
/// @param jugador Referencia al jugador
/// @param mazo Referencia al mazo a eliminar
/// @return true si se elimina correctamente, false si no se encuentra
bool eliminarMazoAJugador(Jugador*& jugador, Mazo*& mazo){

    // if list empty
    if (jugador->mazos == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (jugador->mazos->mazos->idMazo == mazo->idMazo){
        MazosJugador* toDelete = jugador->mazos;
        jugador->mazos = toDelete->proximo;
        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    MazosJugador* temp = jugador->mazos;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->mazos->idMazo != mazo->idMazo){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    MazosJugador* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return true;
}

/// @brief Busca un mazo por su ID
/// @param head Puntero al inicio de la lista
/// @param idMazo ID del mazo a buscar
/// @return Puntero al mazo encontrado o NULL si no existe
Mazo* buscarMazo(Mazo*& head, int idMazo){

    // Check if ID is valid
    if (idMazo < 0){
        return NULL;
    }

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

/// @brief Crea un nuevo mazo y lo agrega a la lista
/// @param head Puntero al inicio de la lista
/// @param idMazo ID del nuevo mazo
/// @param nombreMazo Nombre del mazo
/// @param tipoMazo Tipo del mazo
/// @param idJugador ID del jugador propietario
/// @return true si se crea correctamente, false si hay un error
bool crearMazo(Mazo*& head, Jugador*& jugador, int idMazo, string nombreMazo, string tipoMazo, int idJugador){

    // check if data is valid
    if (idMazo < 0 || nombreMazo == "" || tipoMazo == "" || idJugador < 0){
        return false;
    }

    // check if ID is unique
    if (buscarMazo(head, idMazo) != NULL){
        return false;
    }

    // create new mazo
    Mazo* nuevoMazo = new Mazo(idMazo, nombreMazo, tipoMazo, idJugador);

    // if list was empty
    if (head == NULL){
        head = nuevoMazo;
        agregarMazoAJugador(jugador, nuevoMazo);
        return true;
    }

    // if not empty, start going through
    Mazo* temp = head;

    while (temp->proximo != NULL){
        temp = temp->proximo;
    }

    temp->proximo = nuevoMazo;
    agregarMazoAJugador(jugador, nuevoMazo);
    return true;
}

/// @brief Modifica los valores de un mazo, if you dont want to change a value, just pass the same value again
/// @param head Puntero al inicio de la lista
/// @param idMazo ID del mazo a modificar
/// @param nombreMazo Nuevo nombre del mazo
/// @param tipoMazo Nuevo tipo del mazo
/// @param idJugador Nuevo ID del propietario
/// @return true si se modifica correctamente, false si hay un error
bool modificarMazo(Mazo*& head, int idMazo, string nombreMazo, string tipoMazo, int idJugador){

    // check if data is valid
    if (idMazo < 0 || nombreMazo == "" || tipoMazo == "" || idJugador < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // look for mazo
    Mazo* mazo = buscarMazo(head, idMazo);

    // if carta not found
    if (mazo == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    mazo->nombreMazo = nombreMazo;
    mazo->tipoMazo = tipoMazo;

    return true;
}

/// @brief Elimina un mazo si no tiene cartas
/// @param head Puntero al inicio de la lista
/// @param idMazo ID del mazo a eliminar
/// @return true si se elimina correctamente, false si hay un error (mazo no existe o tiene cartas)
bool eliminarMazo(Mazo*& head, Jugador*& jugador, int idMazo){

    // check if ID is valid
    if (idMazo < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }


    // if its not empty

    // check if we need to delete the head
    if (head->idMazo == idMazo){
        Mazo* toDelete = head;

        if (toDelete->listaCartas != NULL){
            return false;
        }

        head = toDelete->proximo;
        eliminarMazoAJugador(jugador, toDelete);
        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Mazo* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idMazo != idMazo){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    Mazo* toDelete = temp->proximo;

    if (toDelete->listaCartas != NULL){
        return false;
    }

    temp->proximo = temp->proximo->proximo;
    eliminarMazoAJugador(jugador, toDelete);
    delete toDelete;
    return true;
}

// ===

/// @brief Cuenta la cantidad de cartas en un mazo (máximo 8)
/// @param mazo Referencia al mazo
/// @return Cantidad de cartas en el mazo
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

/// @brief Busca una carta en un mazo
/// @param mazo Referencia al mazo
/// @param carta Referencia a la carta a buscar
/// @return Puntero al nodo de carta en el mazo o NULL si no existe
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

/// @brief Agrega una carta a un mazo (máximo 8)
/// @param mazo Referencia al mazo
/// @param carta Referencia a la carta a agregar
/// @return true si se agrega correctamente, false si hay un error (mazo lleno o carta ya en mazo)
bool agregarCartaAMazo(Mazo*& mazo, Carta*& carta){

    // check how many cards there are if its equal to 8 we cant add more, also check if the card is already in the mazo
    if (contarCartaEnMazo(mazo) >= 8 || buscarCartaEnMazo(mazo, carta) != NULL){
        return false;
    }

    // create new node
    ListaCartas* newCarta = new ListaCartas(carta);

    // if empty we can add without having to check how many there are
    if (mazo->listaCartas == NULL){
        mazo->listaCartas = newCarta;
        return true;
    }

    // if it passed the check we can go ahead and add it
    newCarta->proximo = mazo->listaCartas;
    mazo->listaCartas = newCarta;
    return true;
}

/// @brief Elimina una carta de un mazo
/// @param mazo Referencia al mazo
/// @param carta Referencia a la carta a eliminar
/// @return true si se elimina correctamente, false si no se encuentra
bool eliminarCartaDeMazo(Mazo*& mazo, Carta*& carta){

    // if list empty
    if (mazo->listaCartas == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (mazo->listaCartas->carta->idCarta == carta->idCarta){
        ListaCartas* toDelete = mazo->listaCartas;
        mazo->listaCartas = toDelete->proximo;
        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    ListaCartas* temp = mazo->listaCartas;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->carta->idCarta != carta->idCarta){
        temp = temp->proximo;
    }

    // not found in listss
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    ListaCartas* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return true;
}

/*
=======================
FUNCIONES DE JUGADORES
=======================
*/

/// @brief Busca un jugador por su ID
/// @param head Puntero al inicio de la lista
/// @param idJugador ID del jugador a buscar
/// @return Puntero al jugador encontrado o NULL si no existe
Jugador* buscarJugador(Jugador*& head, int idJugador){
    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Jugador* temp = head;

    while(temp != NULL){
        if (temp->idJugador == idJugador){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

/// @brief Agrega un jugador a la lista (doblemente enlazada, ordenada por nombre)
/// @param head Puntero al inicio de la lista
/// @param tail Puntero al final de la lista
/// @param clanes Puntero al inicio de la lista de clanes
/// @param arenas Puntero al inicio de la lista de arenas
/// @param idJugador ID del nuevo jugador
/// @param nombreUsuario Nombre de usuario del jugador
/// @param nivelRey Nivel del rey del jugador
/// @param trofeos Cantidad de trofeos del jugador
/// @param idArena ID de la arena del jugador
/// @param idClan ID del clan del jugador
/// @return true si se agrega correctamente, false si hay un error (ID no único o datos inválidos)
bool agregarJugador(Jugador*& head, Jugador*& tail, Clan*& clanes, Arena*& arenas, int idJugador, string nombreUsuario, int nivelRey, int trofeos, int idArena, int idClan){

    // check if data is valid
    if (idJugador < 0 || nombreUsuario == "" || nivelRey < 0 || trofeos < 0 || idArena < 0 || idClan < 0){
        return false;
    }

    Clan* clan = NULL;
    if (idClan > 0){
        clan = buscarClan(clanes, idClan);
        if (clan == NULL){
            return false;
        }
    }

    Arena* arena = NULL;
    if (idArena > 0){
        arena = buscarArena(arenas, idArena);
        if (arena == NULL){
            return false;
        }

        if (trofeos < arena->trofeosMin || trofeos > arena->trofeosMax){
            return false;
        }
    }

    // check if ID is unique
    if (buscarJugador(head, idJugador) != NULL){
        return false;
    }

    // create new player
    Jugador* newPlayer = new Jugador(idJugador, nombreUsuario, nivelRey, trofeos, 0, 0);

    // if empty
    if (head == NULL){
        head = newPlayer;
        tail = newPlayer;
    } else if (nombreUsuario < head->nombreUsuario) {
        // insert at the head
        newPlayer->proximo = head;
        head->anterior = newPlayer;
        head = newPlayer;
    } else {
        // insert at the end or in the middle
        Jugador* temp = head;

        while (temp->proximo != NULL && nombreUsuario > temp->proximo->nombreUsuario){
            temp = temp->proximo;
        }

        newPlayer->proximo = temp->proximo;
        newPlayer->anterior = temp;

        if (temp->proximo != NULL){
            temp->proximo->anterior = newPlayer;
        } else {
            tail = newPlayer;
        }

        temp->proximo = newPlayer;
    }

    if (clan != NULL){
        agregarJugadorAClan(clan, newPlayer);
    }

    if (arena != NULL){
        agregarJugadorAArena(arena, newPlayer);
    }

    return true;
}

/// @brief Modifica los valores de un jugador, if you dont want to change a value, just pass the same value again
/// @param head Puntero al inicio de la lista
/// @param idJugador ID del jugador a modificar
/// @param nombreUsuario Nuevo nombre de usuario
/// @param nivelRey Nuevo nivel del rey
/// @param trofeos Nuevos trofeos
/// @return true si se modifica correctamente, false si hay un error (jugador no encontrado o datos inválidos)
bool modificarJugador(Jugador*& head, int idJugador, string nombreUsuario, int nivelRey, int trofeos){

    // check if data is valid
    if (idJugador < 0 || nombreUsuario == "" || nivelRey < 0 || trofeos < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // look for Jugador
    Jugador* jugador = buscarJugador(head, idJugador);

    // if carta not found
    if (jugador == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    jugador->nombreUsuario = nombreUsuario;
    jugador->nivelRey = nivelRey;
    jugador->trofeos = trofeos;

    return true;
}

/// @brief Elimina un jugador de la lista (doblemente enlazada)
/// @param head Puntero al inicio de la lista
/// @param tail Puntero al final de la lista
/// @param idJugador ID del jugador a eliminar
/// @return true si se elimina correctamente, false si hay un error (jugador no encontrado o tiene mazos asignados)
bool eliminarJugador(Jugador*& head, Jugador*& tail, int idJugador){

    // if list empty
    if (head == NULL){
        return false;
    }

    // check if ID is valid
    if (idJugador < 0){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (head->idJugador == idJugador){

        if (head->mazos != NULL || head->idClan != 0 || head->idArena != 0){
            return false;
        }

        Jugador* toDelete = head;
        head = toDelete->proximo;

        if (head != NULL){
            head->anterior = NULL;
        } else {
            tail = NULL;
        }

        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Jugador* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idJugador != idJugador){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found

    // check if the player has mazos assigned or is in a clan or arena, if so we cant delete
    if (temp->proximo->mazos != NULL || temp->proximo->idClan != 0 || temp->proximo->idArena != 0){
        return false;
    }

    Jugador* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;

    if (temp->proximo != NULL){
        temp->proximo->anterior = temp;
    } else {
        tail = temp;
    }

    delete toDelete;
    return true;
}

/*
=======================
FUNCIONES DE CLANES
=======================
*/

/// @brief Busca un clan por su ID (circular)
/// @param head Puntero al inicio de la lista circular
/// @param idClan ID del clan a buscar
/// @return Puntero al clan encontrado o NULL si no existe
Clan* buscarClan(Clan*& head, int idClan){
    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Clan* temp = head;

    do {
        if (temp->idClan == idClan){
            return temp;
        }
        temp = temp->proximo;
    } while(temp != head);

    // if not found
    return NULL;
}

/// @brief [DO NOT USE INDEX 0 FOR CLANES, IT MEANS NO CLAN] Crea un nuevo clan y lo agrega a la lista circular
/// @param head Puntero al inicio de la lista circular
/// @param idClan ID del nuevo clan
/// @param nombreClan Nombre del clan
/// @param region Región del clan
/// @param cantidadMiembros Cantidad de miembros del clan
/// @param puntajeClan Puntaje del clan
/// @return true si se crea correctamente, false si hay un error (ID no único o datos inválidos)
bool crearClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan){

    // check if data is valid
    if (idClan < 0 || nombreClan == "" || region == "" || cantidadMiembros < 0 || puntajeClan < 0){
        return false;
    }

    // check if ID is unique
    if (buscarClan(head, idClan) != NULL){
        return false;
    }

    //create new clan
    Clan* newClan = new Clan(idClan, nombreClan, region, cantidadMiembros, puntajeClan);

    // if list empty
    if (head == NULL){
        head = newClan;
        head->proximo = head;
        return true;
    }

    // if not empty
    Clan* temp = head;

    while (temp->proximo != head){
        temp = temp->proximo;
    }

    temp->proximo = newClan;
    newClan->proximo = head;
    return true;
}

/// @brief Modifica los valores de un clan, if you dont want to change a value, just pass the same value again
/// @param head Puntero al inicio de la lista
/// @param idClan ID del clan a modificar
/// @param nombreClan Nuevo nombre del clan
/// @param region Nueva región del clan
/// @param cantidadMiembros Nuevo número de miembros
/// @param puntajeClan Nuevo puntaje del clan
/// @return true si se modifica correctamente, false si hay un error (clan no encontrado o datos inválidos)
bool modificarClan(Clan*& head, int idClan, string nombreClan, string region, int cantidadMiembros, int puntajeClan){
    // if list empty
    if (head == NULL){
        return false;
    }

    // check if data is valid
    if (idClan < 0 || nombreClan == "" || region == "" || cantidadMiembros < 0 || puntajeClan < 0){
        return false;
    }

    // look for clan
    Clan* clan = buscarClan(head, idClan);

    // if clan not found
    if (clan == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    clan->nombreClan = nombreClan;
    clan->region = region;
    clan->cantidadMiembros = cantidadMiembros;
    clan->puntajeClan = puntajeClan;
    return true;
}

/// @brief Elimina un clan de la lista circular
/// @param head Puntero al inicio de la lista circular
/// @param idClan ID del clan a eliminar
/// @return true si se elimina correctamente, false si hay un error (clan no encontrado o tiene jugadores asignados)
bool eliminarClan(Clan*& head, int idClan){
    // if list empty
    if (head == NULL){
        return false;
    }

    // check if ID is valid
    if (idClan < 0){
        return false;
    }

    // if its not empty
    // check if we need to delete the head
    if (head->idClan == idClan){
        Clan* toDelete = head;

        // DO NOT DELETE IF THERE ARE STILL PLAYERS IN THE CLAN
        if (toDelete->jugadores != NULL){
            return false;
        }

        // check if its the only node
        if (head->proximo == head){
            head = NULL;
        } else {
            Clan* temp = head;

            while (temp->proximo != head){
                temp = temp->proximo;
            }

            temp->proximo = head->proximo;
            head = head->proximo;
        }

        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Clan* temp = head;

    while (temp->proximo != head && temp->proximo->idClan != idClan){
        temp = temp->proximo;
    }

    // not found in list
    if (temp->proximo == head){
        return false;
    }

    // if found
    Clan* toDelete = temp->proximo;

    // DO NOT DELETE IF THERE ARE STILL PLAYERS IN THE CLAN
    if (toDelete->jugadores != NULL){
        return false;
    }

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return true;
}

// ===

/// @brief Busca un jugador en un clan
/// @param clan Referencia al clan
/// @param jugador Referencia al jugador a buscar
/// @return Puntero al nodo del jugador en el clan o NULL si no existe
ListaJugadores* buscarJugadorEnClan(Clan*& clan, Jugador*& jugador){
    // check if list empty
    if (clan->jugadores == NULL){
        return NULL;
    }

    // if list not empty
    ListaJugadores* temp = clan->jugadores;

    while(temp != NULL){
        if (temp->jugador->idJugador == jugador->idJugador){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

/// @brief Agrega un jugador a un clan
/// @param clan Referencia al clan
/// @param jugador Referencia al jugador a agregar
/// @return true si se agrega correctamente, false si hay un error (jugador ya en clan)
bool agregarJugadorAClan(Clan*& clan, Jugador*& jugador){

    ListaJugadores* newPlayer = new ListaJugadores(jugador);

    // check if player is already in a clan
    if (jugador->idClan != 0){
        return false;
    }

    jugador->idClan = clan->idClan;

    // check if empty
    if (clan->jugadores == NULL){
        clan->jugadores = newPlayer;
        return true;
    }

    // if not empty, add to the beginning
    newPlayer->proximo = clan->jugadores;
    clan->jugadores = newPlayer;
    return true;
}

/// @brief Elimina un jugador de un clan
/// @param clan Referencia al clan
/// @param jugador Referencia al jugador a eliminar
/// @return true si se elimina correctamente, false si no se encuentra
bool eliminarJugadorDeClan(Clan*& clan, Jugador*& jugador){
    // if list empty
    if (clan->jugadores == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (clan->jugadores->jugador->idJugador == jugador->idJugador){
        ListaJugadores* toDelete = clan->jugadores;
        clan->jugadores = toDelete->proximo;
        delete toDelete;
        jugador->idClan = 0;
        return true;
    }

    // if it wasnt the head, check the list
    ListaJugadores* temp = clan->jugadores;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->jugador->idJugador != jugador->idJugador){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    ListaJugadores* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    jugador->idClan = 0;
    return true;
}

/*
=======================
FUNCIONES DE ARENAS
=======================
*/

/// @brief Busca una arena por su ID
/// @param head Puntero al inicio de la lista
/// @param idArena ID de la arena a buscar
/// @return Puntero a la arena encontrada o NULL si no existe
Arena* buscarArena(Arena*& head, int idArena){

    // check if ID is valid
    if (idArena < 0){
        return NULL;
    }

    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Arena* temp = head;

    while(temp != NULL){
        if (temp->idArena == idArena){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

/// @brief [DO NOT CREATE ARENAS WITH INDEX 0, THAT IS NO ARENA] Crea una nueva arena
/// @param head Puntero al inicio de la lista
/// @param idArena ID de la nueva arena
/// @param nombreArena Nombre de la arena
/// @param trofeosMin Trofeos mínimos requeridos
/// @param trofeosMax Trofeos máximos para entrar
/// @return true si se crea correctamente, false si hay un error (ID no único o datos inválidos)
bool agregarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax){

    // check if data is valid
    if (idArena < 0 || nombreArena == "" || trofeosMin < 0 || trofeosMax < 0 || trofeosMin > trofeosMax){
        return false;
    }

    // check if ID is unique
    if (buscarArena(head, idArena) != NULL){
        return false;
    }

    // create new arena
    Arena* newArena = new Arena(idArena, nombreArena, trofeosMin, trofeosMax);

    // if list empty
    if (head == NULL){
        head = newArena;
        return true;
    }

    // if not empty, add to the beginning
    newArena->proximo = head;
    head = newArena;
    return true;
}

/// @brief Modifica los valores de una arena, if you dont want to change a value, just pass the same value again
/// @param head Puntero al inicio de la lista
/// @param idArena ID de la arena a modificar
/// @param nombreArena Nuevo nombre de la arena
/// @param trofeosMin Nuevos trofeos mínimos
/// @param trofeosMax Nuevos trofeos máximos
/// @return true si se modifica correctamente, false si hay un error (arena no encontrada o datos inválidos)
bool modificarArena(Arena*& head, int idArena, string nombreArena, int trofeosMin, int trofeosMax){
    // if list empty
    if (head == NULL){
        return false;
    }

    // check if data is valid
    if (idArena < 0 || nombreArena == "" || trofeosMin < 0 || trofeosMax < 0 || trofeosMin > trofeosMax){
        return false;
    }

    // look for arena
    Arena* arena = buscarArena(head, idArena);

    // if arena not found
    if (arena == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    arena->nombreArena = nombreArena;
    arena->trofeosMin = trofeosMin;
    arena->trofeosMax = trofeosMax;

    return true;
}

/// @brief Elimina una arena de la lista
/// @param head Puntero al inicio de la lista
/// @param idArena ID de la arena a eliminar
/// @return true si se elimina correctamente, false si hay un error (arena no encontrada o tiene jugadores asignados)
bool eliminarArena(Arena*& head, int idArena){

    // check if ID is valid
    if (idArena < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (head->idArena == idArena){
        Arena* toDelete = head;

        // DO NOT DELETE IF THERE ARE STILL PLAYERS IN THE ARENA
        if (toDelete->jugadores != NULL){
            return false;
        }

        head = toDelete->proximo;
        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Arena* temp = head;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->idArena != idArena){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    Arena* toDelete = temp->proximo;

    // DO NOT DELETE IF THERE ARE STILL PLAYERS IN THE ARENA
    if (toDelete->jugadores != NULL){
        return false;
    }

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    return true;
}

// ===

/// @brief Busca un jugador en una arena
/// @param clan Referencia a la arena
/// @param jugador Referencia al jugador a buscar
/// @return Puntero al nodo del jugador en la arena o NULL si no existe
MiembrosArena* buscarJugadorEnArena(Arena*& clan, Jugador*& jugador){
    // check if list empty
    if (clan->jugadores == NULL){
        return NULL;
    }

    // if list not empty
    MiembrosArena* temp = clan->jugadores;

    while(temp != NULL){
        if (temp->jugador->idJugador == jugador->idJugador){
            return temp;
        }
        temp = temp->proximo;
    }

    // if not found
    return NULL;
}

/// @brief Agrega un jugador a una arena
/// @param clan Referencia a la arena
/// @param jugador Referencia al jugador a agregar
/// @return true si se agrega correctamente, false si hay un error (jugador ya en arena o no cumple requisitos de trofeos)
bool agregarJugadorAArena(Arena*& clan, Jugador*& jugador){

    // check if player is already in an arena
    if (jugador->idArena != 0){
        return false;
    }

    // check if player has correct trophies to enter the arena
    if (jugador->trofeos < clan->trofeosMin || jugador->trofeos > clan->trofeosMax){
        return false;
    }

    MiembrosArena* newPlayer = new MiembrosArena(jugador);

    // check if empty
    if (clan->jugadores == NULL){
        clan->jugadores = newPlayer;
        jugador->idArena = clan->idArena;
        return true;
    }

    // if not empty, add to the beginning
    newPlayer->proximo = clan->jugadores;
    clan->jugadores = newPlayer;
    jugador->idArena = clan->idArena;
    return true;
}

/// @brief Elimina un jugador de una arena
/// @param clan Referencia a la arena
/// @param jugador Referencia al jugador a eliminar
/// @return true si se elimina correctamente, false si no se encuentra
bool eliminarJugadorDeArena(Arena*& clan, Jugador*& jugador){
    // if list empty
    if (clan->jugadores == NULL){
        return false;
    }

    // if its not empty

    // check if we need to delete the head
    if (clan->jugadores->jugador->idJugador == jugador->idJugador){
        MiembrosArena* toDelete = clan->jugadores;
        clan->jugadores = toDelete->proximo;
        delete toDelete;
        jugador->idArena = 0;
        return true;
    }

    // if it wasnt the head, check the list
    MiembrosArena* temp = clan->jugadores;

    while (temp != NULL && temp->proximo != NULL && temp->proximo->jugador->idJugador != jugador->idJugador){
        temp = temp->proximo;
    }

    // not found in list
    if (temp == NULL || temp->proximo == NULL){
        return false;
    }

    // if found
    MiembrosArena* toDelete = temp->proximo;

    temp->proximo = temp->proximo->proximo;
    delete toDelete;
    jugador->idArena = 0;
    return true;
}

/*
=======================
FUNCIONES DE BATALLA
=======================
*/

/// @brief Busca una batalla por su ID
/// @param head Puntero al inicio de la lista circular
/// @param idBatalla ID de la batalla a buscar
/// @return Puntero a la batalla encontrada o NULL si no existe
Batalla* buscarBatalla(Batalla*& head, int idBatalla){

    if (idBatalla < 0){
        return NULL;
    }

    // check if list empty
    if (head == NULL){
        return NULL;
    }

    // if list not empty
    Batalla* temp = head;

    do {
        if (temp->idBatalla == idBatalla){
            return temp;
        }
        temp = temp->proximo;
    } while(temp != head);

    // if not found
    return NULL;
}

/// @brief Verifica que los datos de una batalla sean válidos
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @param mazos Puntero al inicio de la lista de mazos
/// @param arenas Puntero al inicio de la lista de arenas
/// @param idJugador1 ID del primer jugador
/// @param idJugador2 ID del segundo jugador
/// @param idMazo1 ID del mazo del primer jugador
/// @param idMazo2 ID del mazo del segundo jugador
/// @param idArena ID de la arena
/// @param ganador ID del ganador
/// @return true si todos los datos son válidos, false si hay algún error
bool verificarDatosBatalla(Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int idArena, int ganador){
    
    // verificar que jugadores existen
    Jugador* j1 = buscarJugador(jugadores, idJugador1);
    Jugador* j2 = buscarJugador(jugadores, idJugador2);
    
    if (j1 == NULL || j2 == NULL){
        return false;
    }

    if (idJugador1 == idJugador2){
        return false;
    }

    // verificar que el ganador sea uno de los dos jugadores
    if (ganador != idJugador1 && ganador != idJugador2){
        return false;
    }

    // verificar que las tengan diferencia max de 100 
    if (abs(j1->trofeos - j2->trofeos) > 100){
        return false;
    }
    
    // verificar que mazos existen
    Mazo* m1 = buscarMazo(mazos, idMazo1);
    Mazo* m2 = buscarMazo(mazos, idMazo2);
    
    if (m1 == NULL || m2 == NULL){
        return false;
    }

    if (m1->idMazo == m2->idMazo){
        return false;
    }
    
    // verificar que los mazos pertenecen a los jugadores correctos
    if (m1->idJugador != idJugador1 || m2->idJugador != idJugador2){
        return false;
    }

    // verificar que los mazos tengan 8 cartas
    if (contarCartaEnMazo(m1) != 8 || contarCartaEnMazo(m2) != 8){
        return false;
    }
    
    // verificar que la arena existe
    Arena* arena = buscarArena(arenas, idArena);
    
    if (arena == NULL){
        return false;
    }

    // verificar que trofeos de los jugadores cumplen con los requisitos de la arena
    if (j1->trofeos < arena->trofeosMin || j1->trofeos > arena->trofeosMax || j2->trofeos < arena->trofeosMin || j2->trofeos > arena->trofeosMax){
        return false;
    }
    
    return true;
}

/// @brief Crea una nueva batalla circular
/// @param head Puntero al inicio de la lista circular
/// @param idBatalla ID de la nueva batalla
/// @param idJugador1 ID del primer jugador
/// @param idJugador2 ID del segundo jugador
/// @param idMazo1 ID del mazo del primer jugador
/// @param idMazo2 ID del mazo del segundo jugador
/// @param ganador ID del ganador
/// @param duracion Duración de la batalla en segundos
/// @param IDArena ID de la arena donde se jugó
/// @param fecha Fecha de la batalla
/// @return true si se crea correctamente, false si hay un error (ID no único o datos inválidos)
bool agregarBatalla(Batalla*& head, Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int duracion, int IDArena, string fecha){

    // check if data is valid
    if (idBatalla < 0 || idJugador1 < 0 || idJugador2 < 0 || idMazo1 < 0 || idMazo2 < 0 || ganador < 0 || duracion < 0 || IDArena < 0 || fecha == ""){
        return false;
    }

    // check if data is valid
    if (verificarDatosBatalla(jugadores, mazos, arenas, idJugador1, idJugador2, idMazo1, idMazo2, IDArena, ganador) == false){
        return false;
    }


    // check if ID is unique
    if (buscarBatalla(head, idBatalla) != NULL){
        return false;
    }

    // create new battle
    Batalla* newBattle = new Batalla(idBatalla, idJugador1, idJugador2, idMazo1, idMazo2, ganador, buscarJugador(jugadores, idJugador1)->trofeos, buscarJugador(jugadores, idJugador2)->trofeos, duracion, IDArena, fecha);

    // add and subtract 25 coronas depending on who won
    if (ganador == idJugador1){
        buscarJugador(jugadores, idJugador1)->trofeos += 25;
        buscarJugador(jugadores, idJugador2)->trofeos -= 25;
    } else {
        buscarJugador(jugadores, idJugador1)->trofeos -= 25;
        buscarJugador(jugadores, idJugador2)->trofeos += 25;
    }

    // if list empty
    if (head == NULL){
        head = newBattle;
        head->proximo = head;
        head->anterior = head;
        return true;
    }

    // if not empty, add to the end
    Batalla* temp = head;
    while (temp->proximo != head){
        temp = temp->proximo;
    }

    temp->proximo = newBattle;
    newBattle->anterior = temp;
    newBattle->proximo = head;
    head->anterior = newBattle;
    return true;
}

/// @brief Modifica los valores de una batalla
/// @param head Puntero al inicio de la lista
/// @param idBatalla ID de la batalla a modificar
/// @param idJugador1 Nuevo ID del primer jugador
/// @param idJugador2 Nuevo ID del segundo jugador
/// @param idMazo1 Nuevo ID del mazo del jugador 1
/// @param idMazo2 Nuevo ID del mazo del jugador 2
/// @param ganador Nuevo ganador
/// @param duracion Nueva duración
/// @param IDArena Nuevo ID de arena
/// @param fecha Nueva fecha
/// @return true si se modifica correctamente, false si hay un error (batalla no encontrada o datos inválidos)
bool modificarBatalla(Batalla*& head, Jugador*& jugadores, Mazo*& mazos, Arena*& arenas, int idBatalla, int idJugador1, int idJugador2, int idMazo1, int idMazo2, int ganador, int duracion, int IDArena, string fecha){

    // check if data is valid
    if (idBatalla < 0 || idJugador1 < 0 || idJugador2 < 0 || idMazo1 < 0 || idMazo2 < 0 || ganador < 0 || duracion < 0 || IDArena < 0 || fecha == ""){
        return false;
    }

    // check if data is valid
    if (verificarDatosBatalla(jugadores, mazos, arenas, idJugador1, idJugador2, idMazo1, idMazo2, IDArena, ganador) == false){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // look for battle
    Batalla* battle = buscarBatalla(head, idBatalla);

    // if battle not found
    if (battle == NULL){
        return false;
    }

    // reset everything, if you dont want it changed, just pass what u already had
    battle->idJugador1 = idJugador1;
    battle->idJugador2 = idJugador2;
    battle->idMazo1 = idMazo1;
    battle->idMazo2 = idMazo2;
    battle->ganador = ganador;
    battle->coronasJ1 = buscarJugador(jugadores, idJugador1)->trofeos;
    battle->coronasJ2 = buscarJugador(jugadores, idJugador2)->trofeos;
    battle->duracion = duracion;
    battle->idArena = IDArena;
    battle->fecha = fecha;

    return true;
}

/// @brief Elimina una batalla de la lista circular
/// @param head Puntero al inicio de la lista circular
/// @param idBatalla ID de la batalla a eliminar
/// @return true si se elimina correctamente, false si hay un error (batalla no encontrada)
bool eliminarBatalla(Batalla*& head, int idBatalla){

    // check if ID is valid
    if (idBatalla < 0){
        return false;
    }

    // if list empty
    if (head == NULL){
        return false;
    }

    // if its not empty
    // check if we need to delete the head
    if (head->idBatalla == idBatalla){
        Batalla* toDelete = head;

        // check if its the only node
        if (head->proximo == head){
            head = NULL;
        } else {
            Batalla* temp = head;

            while (temp->proximo != head){
                temp = temp->proximo;
            }

            temp->proximo = head->proximo;
            head->proximo->anterior = temp;
            head = head->proximo;
        }

        delete toDelete;
        return true;
    }

    // if it wasnt the head, check the list
    Batalla* temp = head;

    while (temp->proximo != head && temp->proximo->idBatalla != idBatalla){
        temp = temp->proximo;
    }

    // not found in list
    if (temp->proximo == head){
        return false;
    }

    // if found
    Batalla* toDelete = temp->proximo;
    temp->proximo = temp->proximo->proximo;
    temp->proximo->anterior = temp;
    delete toDelete;
    return true;
}
