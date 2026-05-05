#include "estructuras.h"
#include "listas.h"
#include "logica.h"
#include "menu.h"
#include <iostream>
 
int main() {
    Carta*   cartas   = NULL;
    Mazo*    mazos    = NULL;
    Jugador* jugadores     = NULL;
    Jugador* jugadoresTail = NULL;
    Clan*    clanes   = NULL;
    Arena*   arenas   = NULL;
    Batalla* batallas = NULL;
 
    cargarDatosIniciales(cartas, mazos, jugadores, jugadoresTail, clanes, arenas, batallas);
    menuPrincipal(cartas, mazos, jugadores, jugadoresTail, clanes, arenas, batallas);
 
    return 0;
}
 
