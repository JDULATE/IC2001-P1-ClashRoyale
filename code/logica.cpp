#include <iostream>
#include <string>
#include "estructuras.h"
#include "listas.h"
#include "logica.h"

using namespace std;

//Estadisticas del mazo
/// @brief Suma el costoElixir de todas las cartas del mazo.
int calcularElixirTotal(Mazo*& mazo) {
    int total = 0;
    ListaCartas* temp = mazo->listaCartas;
    while (temp != NULL) {
        total += temp->carta->costoElixir;
        temp = temp->proximo;
    }
    return total;
}

/// @brief Promedio del costoElixir.
float calcularElixirPromedio(Mazo*& mazo) {
    int n = contarCartaEnMazo(mazo);
    if (n == 0) return 0.0f;
    return static_cast<float>(calcularElixirTotal(mazo)) / n;
}

//Simulacion de batalla

/// @brief Registra una batalla con datos ingresados.
///
/// @param jugadores    Lista de jugadores
/// @param mazos        Lista de mazos
/// @param arenas       Lista de arenas
/// @param idJugador1   ID del primer jugador
/// @param idJugador2   ID del segundo jugador
/// @param idMazo1      ID del mazo del jugador 1
/// @param idMazo2      ID del mazo del jugador 2
/// @param idArena      ID de la arena donde se realiza la batalla
/// @param idGanador    ID del jugador ganador (debe ser j1 o j2)
/// @param coronasGanador  Coronas obtenidas por el ganador (1-3)
/// @param coronasPerdedor Coronas obtenidas por el perdedor (0-2)
/// @param duracion     Duración de la batalla en segundos (> 0)
/// @param resultado    Struct donde se guardan las estadísticas calculadas
/// @return true si todos los datos son válidos y el resultado fue generado
bool simularBatalla(Jugador*& jugadores, Mazo*& mazos, Arena*& arenas,
                    int idJugador1, int idJugador2,
                    int idMazo1, int idMazo2, int idArena,
                    int idGanador, int coronasGanador, int coronasPerdedor,
                    int duracion, ResultadoBatalla& resultado) {

    // Validar jugadores, mazos y arena
    if (!verificarDatosBatalla(jugadores, mazos, arenas,
                                idJugador1, idJugador2,
                                idMazo1, idMazo2, idArena,
                                idGanador)) {
        return false;
    }

    // Validar que el ganador sea uno de los dos jugadores
    if (idGanador != idJugador1 && idGanador != idJugador2) {
        cout << "  Error: el ganador debe ser uno de los dos jugadores." << endl;
        return false;
    }

    // Validar coronas
    if (coronasGanador < 1 || coronasGanador > 3) {
        cout << "  Error: las coronas del ganador deben estar entre 1 y 3." << endl;
        return false;
    }
    if (coronasPerdedor < 0 || coronasPerdedor > 2) {
        cout << "  Error: las coronas del perdedor deben estar entre 0 y 2." << endl;
        return false;
    }
    if (coronasPerdedor >= coronasGanador) {
        cout << "  Error: el perdedor no puede tener igual o mas coronas que el ganador." << endl;
        return false;
    }

    // Validar duración
    if (duracion <= 0) {
        cout << "  Error: la duracion debe ser mayor a 0 segundos." << endl;
        return false;
    }

    //uso esto para poder calcular el elixir total y el promedio
    Mazo* m1 = buscarMazo(mazos, idMazo1);
    Mazo* m2 = buscarMazo(mazos, idMazo2);

    resultado.idGanador             = idGanador;
    resultado.coronasGanador        = coronasGanador;
    resultado.coronasPerdedor       = coronasPerdedor;
    resultado.duracion              = duracion;
    resultado.elixirTotalMazo1      = calcularElixirTotal(m1);
    resultado.elixirTotalMazo2      = calcularElixirTotal(m2);
    resultado.elixirPromedioMazo1   = calcularElixirPromedio(m1);
    resultado.elixirPromedioMazo2   = calcularElixirPromedio(m2);

    return true;
}

//Carga de Datos

/// @brief Rellena toda las listas
///

void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos,
                          Jugador*& jugadores, Jugador*& jugadoresTail,
                          Clan*& clanes, Arena*& arenas, Batalla*& batallas) {

    //Creamos las arenas
    agregarArena(arenas, 1,  "Plaza Limon",     0,    299);
    agregarArena(arenas, 2,  "Soda Tapia",           300,  599);
    agregarArena(arenas, 3,  "Crema Especial",     600,  999);
    agregarArena(arenas, 4,  "Santiago Bernabeu", 1000, 1399);
    agregarArena(arenas, 5,  "Plaza Real",       1400, 1799);
    agregarArena(arenas, 6,  "Rosales", 1800, 2199);
    agregarArena(arenas, 7,  "Zona Franca",        2200, 2599);
    agregarArena(arenas, 8,  "Cerro de la Muerte",        2600, 2999);
    agregarArena(arenas, 9,  "Fondo de bikini",       3000, 3399);
    agregarArena(arenas, 10, "Super Mario",       3400, 3999);
    agregarArena(arenas, 11, "Parque Juan Santamaria",     4000, 4999);
    agregarArena(arenas, 12, "Estadio Morera Soto",           5000, 9999);

    //Creamos los clanes
    crearClan(clanes, 1,  "Turing FC",   "Latinoamerica", 0, 45000);
    crearClan(clanes, 2,  "Ensambladores",  "Europa",        0, 52000);
    crearClan(clanes, 3,  "DATIC",    "Norteamerica",  0, 38000);
    crearClan(clanes, 4,  "Circuitos",    "Asia",          0, 61000);
    crearClan(clanes, 5,  "TecVegetal",   "Oceania",       0, 29000);
    crearClan(clanes, 6,  "Trades4life",    "Latinoamerica", 0, 33000);
    crearClan(clanes, 7,  "PS5",   "Europa",        0, 71000);
    crearClan(clanes, 8,  "SeguidoresdeE",    "Norteamerica",  0, 44000);
    crearClan(clanes, 9,  "Redstone",    "Asia",          0, 58000);
    crearClan(clanes, 10, "IngenierosUnited",  "Latinoamerica", 0, 40000);

    //Creamos las Cartas
    // Tropas comunes
    agregarCarta(cartas,  1, "Caballero",        "Comun",      "Tropa",    3, 150, 1000);
    agregarCarta(cartas,  2, "Arqueras", "Comun", "Tropa", 3, 90, 340);
    agregarCarta(cartas,  3, "Duendes", "Comun", "Tropa", 2, 80, 290);
    agregarCarta(cartas,  4, "Gigante", "Raro", "Tropa", 5, 126, 3000);
    agregarCarta(cartas,  5, "Esbirros", "Comun", "Tropa", 3, 90, 320);
    agregarCarta(cartas,  6, "Ejercito de Esqueletos", "Epico", "Tropa", 3, 67, 135);
    agregarCarta(cartas,  7, "Valquiria", "Raro", "Tropa", 4, 196, 960);
    agregarCarta(cartas,  8, "Mosquetera", "Raro", "Tropa", 4, 200, 720);
    agregarCarta(cartas,  9, "PEKKA", "Epico", "Tropa", 7, 600, 3300);
    agregarCarta(cartas, 10, "Baby Dragon", "Epico", "Tropa", 4, 156, 1400);
    // Hechizos
    agregarCarta(cartas, 11, "Bola de fuego", "Raro", "Hechizo", 4, 330, 1);
    agregarCarta(cartas, 12, "Rayo", "Epico", "Hechizo", 6, 600, 1);
    agregarCarta(cartas, 13, "Zap", "Comun", "Hechizo", 2, 160, 1);
    agregarCarta(cartas, 14, "Flechas", "Comun", "Hechizo", 3, 112, 1);
    agregarCarta(cartas, 15, "Hielo", "Epico", "Hechizo", 4, 0, 1);
    // Edificios
    agregarCarta(cartas, 16, "Torre Infernal", "Raro", "Edificio", 5, 100, 1200);
    agregarCarta(cartas, 17, "Canon", "Comun", "Edificio", 3, 180, 600);
    agregarCarta(cartas, 18, "Torre Tesla", "Comun", "Edificio", 4, 176, 800);
    // Legendarias
    agregarCarta(cartas, 19, "Megacaballero", "Legendaria", "Tropa", 7, 480, 3000);
    agregarCarta(cartas, 20, "Chispitas", "Legendaria", "Tropa", 6, 700, 1100);
    agregarCarta(cartas, 21, "Lenador", "Legendaria", "Tropa", 4, 280, 960);
    agregarCarta(cartas, 22, "Minero", "Legendaria", "Tropa", 3, 150, 1000);
    agregarCarta(cartas, 23, "Cementerio", "Legendaria", "Hechizo", 5, 67, 1);
    agregarCarta(cartas, 24, "Mago de Hielo", "Legendaria", "Tropa", 3, 80, 640);

    //Creamos los Jugadores
    agregarJugador(jugadores, jugadoresTail,  1, "Laura_Fernandez",   13, 4200, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  2, "Rodrigo_Chaves",  11, 1500, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  3, "JDULATE",   12, 2300, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  4, "rgsdan",    10,  950, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  5, "Tfue",    9,  450, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  6, "SurgicalGoblin",     14, 4300, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  7, "TheGrefg",     11, 2280, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  8, "CR7",  12, 3150, 0, 0);
    agregarJugador(jugadores, jugadoresTail,  9, "Messi",      10,  980, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 10, "QWERTYNSON",   13, 4250, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 11, "LaCabra7",     8,  460, 0, 0);
    agregarJugador(jugadores, jugadoresTail, 12, "Ronaldo_Cisneros", 11, 1520, 0, 0);
    //ahora voy a hacer las asignaciones
    {
        struct Par { int idJ; int idA; };
        Par asignaciones[] = {
            {1,  11}, 
            {2,   5}, 
            {3,   7}, 
            {4,   3}, 
            {5,   2}, 
            {6,  12}, 
            {7,   6}, 
            {8,   9}, 
            {9,   3},
            {10, 11}, 
            {11,  1}, 
            {12,  6},
        };

        for (auto& p : asignaciones) {
            Jugador* j = buscarJugador(jugadores, p.idJ);
            Arena*   a = buscarArena(arenas, p.idA);
            if (j && a) agregarJugadorAArena(a, j);
        }
    }

    // Asignar jugadores a clanes
    {
        struct Par { int idJ; int idC; };
        Par asignaciones[] = {
            {1,  1}, {2,  2}, {3,  1}, {4,  3},
            {5,  4}, {6,  7}, {7,  2}, {8,  9},
            {9,  5}, {10, 7}, {11, 6}, {12, 8},
        };
        for (auto& p : asignaciones) {
            Jugador* j = buscarJugador(jugadores, p.idJ);
            Clan*    c = buscarClan(clanes, p.idC);
            if (j && c) agregarJugadorAClan(c, j);
        }
    }

    //Mazos: 
    {
        Jugador* j = buscarJugador(jugadores, 1);
        if (j) {
            crearMazo(mazos, j, 1, "Mazo hecho", "Agresivo", 1);
            Mazo* m = buscarMazo(mazos, 1);
            if (m) {
                int ids[] = {19, 11, 1, 2, 13, 17, 7, 9};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 2);
        if (j) {
            crearMazo(mazos, j, 2, "Miner Control", "Control", 2);
            Mazo* m = buscarMazo(mazos, 2);
            if (m) {
                int ids[] = {16, 12, 4, 8, 14, 18, 5, 10};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 3);
        if (j) {
            crearMazo(mazos, j, 3, "Ciclo de montapuercos", "Ciclo", 3);
            Mazo* m = buscarMazo(mazos, 3);
            if (m) {
                int ids[] = {22, 3, 13, 17, 2, 5, 14, 24};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 4);
        if (j) {
            crearMazo(mazos, j, 4, "Golem de elixir", "Rata", 4);
            Mazo* m = buscarMazo(mazos, 4);
            if (m) {
                int ids[] = {9, 4, 7, 11, 1, 2, 18, 14};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 5);
        if (j) {
            crearMazo(mazos, j, 5, "Ciclo de principe", "Ciclo", 5);
            Mazo* m = buscarMazo(mazos, 5);
            if (m) {
                int ids[] = {3, 13, 22, 14, 1, 17, 5, 2};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 6);
        if (j) {
            crearMazo(mazos, j, 6, "Valquiria Control", "Control", 6);
            Mazo* m = buscarMazo(mazos, 6);
            if (m) {
                int ids[] = {15, 16, 8, 4, 12, 7, 10, 14};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 7);
        if (j) {
            crearMazo(mazos, j, 7, "Bridge Spam", "Agresivo", 7);
            Mazo* m = buscarMazo(mazos, 7);
            if (m) {
                int ids[] = {21, 1, 11, 2, 13, 3, 17, 5};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 8);
        if (j) {
            crearMazo(mazos, j, 8, "log Bait", "Bait", 8);
            Mazo* m = buscarMazo(mazos, 8);
            if (m) {
                int ids[] = {23, 16, 4, 12, 8, 7, 14, 18};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 9);
        if (j) {
            crearMazo(mazos, j, 9, "Ballon Control", "Control", 9);
            Mazo* m = buscarMazo(mazos, 9);
            if (m) {
                int ids[] = {17, 18, 1, 7, 2, 13, 14, 4};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 10);
        if (j) {
            crearMazo(mazos, j, 10, "Bridge Spam", "Spam", 10);
            Mazo* m = buscarMazo(mazos, 10);
            if (m) {
                int ids[] = {20, 9, 12, 4, 8, 11, 7, 14};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 11);
        if (j) {
            crearMazo(mazos, j, 11, "2.6", "Ciclo", 11);
            Mazo* m = buscarMazo(mazos, 11);
            if (m) {
                int ids[] = {3, 13, 22, 2, 1, 14, 17, 5};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }
    {
        Jugador* j = buscarJugador(jugadores, 12);
        if (j) {
            crearMazo(mazos, j, 12, "Doble bandida", "Rata", 12);
            Mazo* m = buscarMazo(mazos, 12);
            if (m) {
                int ids[] = {12, 16, 8, 4, 7, 11, 18, 14};
                for (int id : ids) {
                    Carta* c = buscarCarta(cartas, id);
                    if (c) agregarCartaAMazo(m, c);
                }
            }
        }
    }


    //Batallas:
    {
        Jugador* j1p  = buscarJugador(jugadores, 1);   
        Jugador* j10p = buscarJugador(jugadores, 10);  
        Jugador* j6p  = buscarJugador(jugadores, 6);  
        Jugador* j3p  = buscarJugador(jugadores, 3);   
        Jugador* j7p  = buscarJugador(jugadores, 7);   
        Jugador* j2p  = buscarJugador(jugadores, 2);   
        Jugador* j12p = buscarJugador(jugadores, 12);  
        Jugador* j4p  = buscarJugador(jugadores, 4);   
        Jugador* j9p  = buscarJugador(jugadores, 9);   
        Jugador* j5p  = buscarJugador(jugadores, 5);   
        Jugador* j11p = buscarJugador(jugadores, 11);  
        Jugador* j8p  = buscarJugador(jugadores, 8);
        
        //Batallas
        
        agregarBatalla(batallas, jugadores, mazos, arenas,
                       1, 1, 10, 1, 10, 1, 245, 11, "2026-01-10");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       2, 1, 6, 1, 6, 6, 198, 11, "2026-01-15");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       3, 3, 7, 3, 7, 3, 280, 7, "2026-01-20");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       4, 2, 12, 2, 12, 12, 210, 5, "2026-02-01");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       5, 4, 9, 4, 9, 4, 175, 3, "2026-02-05");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       6, 5, 11, 5, 11, 5, 190, 2, "2026-02-10");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       7, 3, 7, 3, 7, 7, 300, 7, "2026-02-15");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       8, 2, 12, 2, 12, 2, 220, 5, "2026-02-20");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       9, 4, 9, 4, 9, 9, 195, 3, "2026-03-01");

        agregarBatalla(batallas, jugadores, mazos, arenas,
                       10, 5, 11, 5, 11, 11, 205, 2, "2026-03-05");
    }
}
