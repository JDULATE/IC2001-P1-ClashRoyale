#include <iostream>
#include <string>
#include "estructuras.h"
#include "listas.h"
#include "logica.h"

using namespace std;
//funcion que calcula el elixir total de un mazo sumando el costo de cada carta
int calcularElixirTotal(Mazo*& mazo) {
    int total = 0;
    ListaCartas* temp = mazo->listaCartas;
    while (temp != NULL) {
        total += temp->carta->costoElixir;
        temp = temp->proximo;
    }
    return total;
}
//funcion que calcula el elixir promedio de un mazo dividiendo el elixir total entre la cantidad de cartas en el mazo
float calcularElixirPromedio(Mazo*& mazo) {
    int n = contarCartaEnMazo(mazo);
    if (n == 0) return 0.0f;
    return static_cast<float>(calcularElixirTotal(mazo)) / n;
}

//Carga de Datos

void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos,
                          Jugador*& jugadores, Jugador*& jugadoresTail,
                          Clan*& clanes, Arena*& arenas, Batalla*& batallas) {

    // 1. ARENAS
    agregarArena(arenas, 1,  "Plaza Limon",              0,    299);
    agregarArena(arenas, 2,  "Soda Tapia",             300,    599);
    agregarArena(arenas, 3,  "Crema Especial",         600,    999);
    agregarArena(arenas, 4,  "Santiago Bernabeu",     1000,   1399);
    agregarArena(arenas, 5,  "Plaza Real",            1400,   1799);
    agregarArena(arenas, 6,  "Rosales",               1800,   2199);
    agregarArena(arenas, 7,  "Zona Franca",           2200,   2599);
    agregarArena(arenas, 8,  "Cerro de la Muerte",    2600,   2999);
    agregarArena(arenas, 9,  "Fondo de bikini",       3000,   3399);
    agregarArena(arenas, 10, "Super Mario",           3400,   3999);
    agregarArena(arenas, 11, "Parque Juan Santamaria", 4000,   4999);
    agregarArena(arenas, 12, "Estadio Morera Soto",    5000,   9999);

    // 2. CLANES
    crearClan(clanes, 1,  "Turing FC",        "Latinoamerica", 0, 45000);
    crearClan(clanes, 2,  "Ensambladores",    "Europa",        0, 52000);
    crearClan(clanes, 3,  "DATIC",            "Norteamerica",  0, 38000);
    crearClan(clanes, 4,  "Circuitos",        "Asia",          0, 61000);
    crearClan(clanes, 5,  "TecVegetal",       "Oceania",       0, 29000);
    crearClan(clanes, 6,  "Trades4life",      "Latinoamerica", 0, 33000);
    crearClan(clanes, 7,  "PS5",              "Europa",        0, 71000);
    crearClan(clanes, 8,  "SeguidoresdeE",    "Norteamerica",  0, 44000);
    crearClan(clanes, 9,  "Redstone",         "Asia",          0, 58000);
    crearClan(clanes, 10, "IngenierosUnited", "Latinoamerica", 0, 40000);

    // 3. CARTAS
    agregarCarta(cartas,  1, "Caballero",             "Comun",      "Tropa",    3, 150, 1000);
    agregarCarta(cartas,  2, "Arqueras",              "Comun",      "Tropa",    3,  90,  340);
    agregarCarta(cartas,  3, "Duendes",               "Comun",      "Tropa",    2,  80,  290);
    agregarCarta(cartas,  4, "Gigante",               "Raro",       "Tropa",    5, 126, 3000);
    agregarCarta(cartas,  5, "Esbirros",              "Comun",      "Tropa",    3,  90,  320);
    agregarCarta(cartas,  6, "Ejercito de Esqueletos", "Epico",      "Tropa",    3,  67,  135);
    agregarCarta(cartas,  7, "Valquiria",             "Raro",       "Tropa",    4, 196,  960);
    agregarCarta(cartas,  8, "Mosquetera",            "Raro",       "Tropa",    4, 200,  720);
    agregarCarta(cartas,  9, "PEKKA",                 "Epico",      "Tropa",    7, 600, 3300);
    agregarCarta(cartas, 10, "Baby Dragon",           "Epico",      "Tropa",    4, 156, 1400);
    agregarCarta(cartas, 11, "Bola de fuego",         "Raro",       "Hechizo",  4, 330,    1);
    agregarCarta(cartas, 12, "Rayo",                  "Epico",      "Hechizo",  6, 600,    1);
    agregarCarta(cartas, 13, "Zap",                   "Comun",      "Hechizo",  2, 160,    1);
    agregarCarta(cartas, 14, "Flechas",               "Comun",      "Hechizo",  3, 112,    1);
    agregarCarta(cartas, 15, "Hielo",                 "Epico",      "Hechizo",  4,   0,    1);
    agregarCarta(cartas, 16, "Torre Infernal",        "Raro",       "Edificio", 5, 100, 1200);
    agregarCarta(cartas, 17, "Canon",                 "Comun",      "Edificio", 3, 180,  600);
    agregarCarta(cartas, 18, "Torre Tesla",           "Comun",      "Edificio", 4, 176,  800);
    agregarCarta(cartas, 19, "Megacaballero",         "Legendaria", "Tropa",    7, 480, 3000);
    agregarCarta(cartas, 20, "Chispitas",             "Legendaria", "Tropa",    6, 700, 1100);
    agregarCarta(cartas, 21, "Lenador",               "Legendaria", "Tropa",    4, 280,  960);
    agregarCarta(cartas, 22, "Minero",                "Legendaria", "Tropa",    3, 150, 1000);
    agregarCarta(cartas, 23, "Cementerio",            "Legendaria", "Hechizo",  5,  67,    1);
    agregarCarta(cartas, 24, "Mago de Hielo",         "Legendaria", "Tropa",    3,  80,  640);

    // 4. JUGADORES
    agregarJugador(jugadores, jugadoresTail,  1, "Laura_Fernandez",  13, 4200, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  2, "Rodrigo_Chaves",   11, 1500, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  3, "JDULATE",          12, 2300, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  4, "rgsdan",           10,  950, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  5, "Tfue",              9,  450, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  6, "SurgicalGoblin",   14, 4300, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  7, "TheGrefg",          11, 2280, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  8, "CR7",              12, 3150, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  9, "Messi",             10,  980, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 10, "QWERTYNSON",        13, 4250, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 11, "LaCabra7",          8,  460, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 12, "Ronaldo_Cisneros", 11, 1520, 0, 0);

    // ASIGNACIONES DE ARENA Y CLAN
    for (int i = 1; i <= 12; i++) {
        Jugador* j = buscarJugador(jugadores, i);
        if (j) {
            // Asignar Arena basada en trofeos iniciales
            Arena* tempA = arenas;
            while (tempA) {
                if (j->trofeos >= tempA->trofeosMin && j->trofeos <= tempA->trofeosMax) {
                    agregarJugadorAArena(tempA, j);
                    break;
                }
                tempA = tempA->proximo;
            }
            // Asignar Clan (Distribución manual simple)
            int clanId = (i % 10) + 1;
            Clan* c = buscarClan(clanes, clanId);
            if (c) agregarJugadorAClan(c, j);
        }
    }

    // 5. MAZOS (8 cartas por mazo)
    int cartasMazo[12][8] = {
        {19, 11, 1, 2, 13, 17, 7, 9}, {16, 12, 4, 8, 14, 18, 5, 10},
        {22, 3, 13, 17, 2, 5, 14, 24}, {9, 4, 7, 11, 1, 2, 18, 14},
        {3, 13, 22, 14, 1, 17, 5, 2}, {15, 16, 8, 4, 12, 7, 10, 14},
        {21, 1, 11, 2, 13, 3, 17, 5}, {23, 16, 4, 12, 8, 7, 14, 18},
        {17, 18, 1, 7, 2, 13, 14, 4}, {20, 9, 12, 4, 8, 11, 7, 14},
        {3, 13, 22, 2, 1, 14, 17, 5}, {12, 16, 8, 4, 7, 11, 18, 14}
    };

    for (int i = 1; i <= 12; i++) {
        Jugador* j = buscarJugador(jugadores, i);
        if (j) {
            crearMazo(mazos, j, i, "Mazo Pro", "Equilibrado", i);
            Mazo* m = buscarMazo(mazos, i);
            for (int k = 0; k < 8; k++) {
                Carta* c = buscarCarta(cartas, cartasMazo[i-1][k]);
                if (c) agregarCartaAMazo(m, c);
            }
        }
    }

    // 6. BATALLAS (Inserción directa sin simulación redundante)[cite: 1]
    agregarBatalla(batallas, jugadores, mazos, arenas, 1, 1, 10, 1, 10, 1, 245, 11, "2026-01-10");
    agregarBatalla(batallas, jugadores, mazos, arenas, 2, 1, 6, 1, 6, 6, 198, 11, "2026-01-15");
    agregarBatalla(batallas, jugadores, mazos, arenas, 3, 3, 7, 3, 7, 3, 280, 7, "2026-01-20");
    agregarBatalla(batallas, jugadores, mazos, arenas, 4, 2, 12, 2, 12, 12, 210, 5, "2026-02-01");
    agregarBatalla(batallas, jugadores, mazos, arenas, 5, 4, 9, 4, 9, 4, 175, 3, "2026-02-05");
    agregarBatalla(batallas, jugadores, mazos, arenas, 6, 5, 11, 5, 11, 5, 190, 2, "2026-02-10");
    agregarBatalla(batallas, jugadores, mazos, arenas, 7, 3, 7, 3, 7, 7, 300, 7, "2026-02-15");
    agregarBatalla(batallas, jugadores, mazos, arenas, 8, 2, 12, 2, 12, 2, 220, 5, "2026-02-20");
    agregarBatalla(batallas, jugadores, mazos, arenas, 9, 4, 9, 4, 9, 9, 195, 3, "2026-03-01");
    agregarBatalla(batallas, jugadores, mazos, arenas, 10, 5, 11, 5, 11, 11, 205, 2, "2026-03-05");
}
