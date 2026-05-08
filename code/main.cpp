#include "estructuras.h"
#include "listas.h"
#include "logica.h"
#include "menu.h"
#include <iostream>
 
/* INTEGRANTES: 

DANIEL RAMOS GUERRERO
JORGE DANIEL ULATE MORA

FECHA DE INICIO: 14 DE ABRIL, 2026
FECHA DE ÚLTIMA MODIFICACIÓN: 7 DE MAYO, 2026

*/

int main() {
    Carta*   cartas   = NULL;
    Mazo*    mazos    = NULL;
    Jugador* jugadores     = NULL;
    Jugador* jugadoresTail = NULL;
    Clan*    clanes   = NULL;
    Arena*   arenas   = NULL;
    Batalla* batallas = NULL;
 
    menuPrincipal(cartas, mazos, jugadores, jugadoresTail, clanes, arenas, batallas);
 
    return 0;
}
 
