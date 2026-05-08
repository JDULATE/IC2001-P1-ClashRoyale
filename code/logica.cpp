#include <iostream>
#include <string>
#include "estructuras.h"
#include "listas.h"
#include "logica.h"

using namespace std;

/*
Declaraciones adelantadas de helpers
*/

int    contarJugadoresArena(Arena* arena);
int    contarMiembrosClan(Clan* clan);
int    contarVictorias(Batalla* batallas, int idJugador);
int    contarUsosCarta(Mazo* mazos, int idCarta);
string nombreJugador(Jugador* jugadores, int idJugador);
string nombreMazo(Mazo* mazos, int idMazo);

/*
Helpers (me ayudan para las estadisticas y los datos)
*/

/// @brief Cuenta la cantidad de jugadores que hay en una arena
/// @param arena Puntero al arena especifico
/// @return cantidad de jugadores que hay en un arena
int contarJugadoresArena(Arena* arena) {
    int n = 0;
    MiembrosArena* temp = arena->jugadores;
    while (temp != NULL) { n++; temp = temp->proximo; }
    return n;
}

/// @brief Cuenta la cantidad de jugadores que hay en un clan
/// @param clan Puntero al clan especifico
/// @return cantidad de jugadores que hay en un clan
int contarMiembrosClan(Clan* clan) {
    int n = 0;
    ListaJugadores* temp = clan->jugadores;
    while (temp != NULL) { n++; temp = temp->proximo; }
    return n;
}

/// @brief Cuenta la cantidad de victorias de un jugador
/// @param batallas Puntero al inicio de la lista de batallas
/// @param idJugador ID del jugador del que se quieren contar las victorias
/// @return cantidad de victorias del jugador
int contarVictorias(Batalla* batallas, int idJugador) {
    if (batallas == NULL) return 0;
    int n = 0;
    Batalla* temp = batallas;
    do {
        if (temp->ganador == idJugador) n++;
        temp = temp->proximo;
    } while (temp != batallas);
    return n;
}

/// @brief Cuenta la cantidad de veces que una carta aparece en los mazos
/// @param mazos Puntero al inicio de la lista de mazos
/// @param idCarta ID de la carta que se quiere contar
/// @return cantidad de veces que la carta aparece en los mazos
int contarUsosCarta(Mazo* mazos, int idCarta) {
    int n = 0;
    Mazo* m = mazos;
    while (m != NULL) {
        ListaCartas* lc = m->listaCartas;
        while (lc != NULL) {
            if (lc->carta->idCarta == idCarta) n++;
            lc = lc->proximo;
        }
        m = m->proximo;
    }
    return n;
}

/// @brief Obtiene el nombre de un jugador por su ID
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @param idJugador ID del jugador del que se quiere obtener el nombre
/// @return nombre del jugador o "?" si no se encuentra
string nombreJugador(Jugador* jugadores, int idJugador) {
    Jugador* j = buscarJugador(jugadores, idJugador);
    if (j == NULL) return "?";
    return j->nombreUsuario;
}

/// @brief Obtiene el nombre de un mazo por su ID
/// @param mazos Puntero al inicio de la lista de mazos
/// @param idMazo ID del mazo del que se quiere obtener el nombre
/// @return nombre del mazo o "?" si no se encuentra
string nombreMazo(Mazo* mazos, int idMazo) {
    Mazo* m = buscarMazo(mazos, idMazo);
    if (m == NULL) return "?";
    return m->nombreMazo;
}

/*
Estadisticas
*/

/// @brief Calcula el total de elixir en un mazo
/// @param mazo Puntero al mazo del que se quiere calcular el total de elixir
/// @return total de elixir en el mazo
int calcularElixirTotal(Mazo*& mazo) {
    int total = 0;
    ListaCartas* temp = mazo->listaCartas;
    while (temp != NULL) {
        total += temp->carta->costoElixir;
        temp = temp->proximo;
    }
    return total;
}

/// @brief Calcula el promedio de elixir en un mazo
/// @param mazo Puntero al mazo del que se quiere calcular el promedio de elixir
/// @return promedio de elixir en el mazo
float calcularElixirPromedio(Mazo*& mazo) {
    int n = contarCartaEnMazo(mazo);
    if (n == 0) return 0.0f;
    // Al convertir a float antes de dividir, se evita la división entera que truncaría los decimales
    return static_cast<float>(calcularElixirTotal(mazo)) / n;
}

/*
Consultas
*/

/// @brief Obtiene la carta más utilizada en los mazos
/// @param mazos Puntero al inicio de la lista de mazos
/// @param cartas Puntero al inicio de la lista de cartas
/// @return puntero a la carta más utilizada o NULL si no hay cartas registradas
Carta* consultaCartaMasUtilizada(Mazo*& mazos, Carta*& cartas) {
    Carta* masUsada = NULL;
    int maxUsos = 0;

    Carta* c = cartas;
    while (c != NULL) {
        int usos = contarUsosCarta(mazos, c->idCarta);
        if (usos > maxUsos) {
            maxUsos = usos;
            masUsada = c;
        }
        c = c->proximo;
    }

    if (masUsada != NULL) {
        int empate = 0;
        Carta* temp = cartas;
        while (temp != NULL) {
            if (contarUsosCarta(mazos, temp->idCarta) == maxUsos) {
                empate++;
            }
            temp = temp->proximo;
        }

        cout << "\n=== Carta mas utilizada ===" << endl;
        if (empate > 1) {
            cout << "Empate entre " << empate << " cartas (" << maxUsos << " usos):" << endl;
            temp = cartas;
            while (temp != NULL) {
                if (contarUsosCarta(mazos, temp->idCarta) == maxUsos) {
                    cout << "  - " << temp->nombre << " (" << temp->rareza << ")" << endl;
                }
                temp = temp->proximo;
            }
        } else {
            cout << "Nombre  : " << masUsada->nombre << endl;
            cout << "Rareza  : " << masUsada->rareza << endl;
            cout << "Usos    : " << maxUsos << endl;
        }
    } else {
        cout << "No hay cartas registradas." << endl;
    }
    return masUsada;
}

/// @brief Obtiene el jugador con más trofeos
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @return puntero al jugador con más trofeos o NULL si no hay jugadores registrados
Jugador* consultaJugadorMasTrofeos(Jugador*& jugadores) {
    Jugador* mejor = NULL;
    Jugador* temp = jugadores;
    while (temp != NULL) {
        if (mejor == NULL || temp->trofeos > mejor->trofeos)
            mejor = temp;
        temp = temp->proximo;
    }

    if (mejor != NULL) {
        int empate = 0;
        temp = jugadores;
        while (temp != NULL) {
            if (temp->trofeos == mejor->trofeos) {
                empate++;
            }
            temp = temp->proximo;
        }

        cout << "\n=== Jugador con mas trofeos ===" << endl;
        if (empate > 1) {
            cout << "Empate entre " << empate << " jugadores (" << mejor->trofeos << " trofeos):" << endl;
            temp = jugadores;
            while (temp != NULL) {
                if (temp->trofeos == mejor->trofeos) {
                    cout << "  - " << temp->nombreUsuario << endl;
                }
                temp = temp->proximo;
            }
        } else {
            cout << "Nombre  : " << mejor->nombreUsuario << endl;
            cout << "Trofeos : " << mejor->trofeos << endl;
        }
    } else {
        cout << "No hay jugadores registrados." << endl;
    }
    return mejor;
}

/// @brief Obtiene el clan con más miembros
/// @param clanes Puntero al inicio de la lista de clanes
/// @return puntero al clan con más miembros o NULL si no hay clanes registrados
Clan* consultaClanMasMiembros(Clan*& clanes) {
    Clan* mejor = NULL;
    int maxMiembros = -1;

    if (clanes == NULL) {
        cout << "No hay clanes registrados." << endl;
        return NULL;
    }

    Clan* temp = clanes;
    do {
        int miembros = contarMiembrosClan(temp);
        if (miembros > maxMiembros) {
            maxMiembros = miembros;
            mejor = temp;
        }
        temp = temp->proximo;
    } while (temp != clanes);

    if (mejor != NULL) {
        int empate = 0;
        Clan* temp2 = clanes;
        do {
            if (contarMiembrosClan(temp2) == maxMiembros) {
                empate++;
            }
            temp2 = temp2->proximo;
        } while (temp2 != clanes);

        cout << "\n=== Clan con mas miembros ===" << endl;
        if (empate > 1) {
            cout << "Empate entre " << empate << " clanes (" << maxMiembros << " miembros):" << endl;
            temp2 = clanes;
            do {
                if (contarMiembrosClan(temp2) == maxMiembros) {
                    cout << "  - " << temp2->nombreClan << endl;
                }
                temp2 = temp2->proximo;
            } while (temp2 != clanes);
        } else {
            cout << "Nombre   : " << mejor->nombreClan << endl;
            cout << "Miembros : " << maxMiembros << endl;
        }
    }
    return mejor;
}

/// @brief Obtiene el mazo con menor promedio de elixir
/// @param mazos Puntero al inicio de la lista de mazos
/// @return puntero al mazo con menor promedio de elixir o NULL si no hay mazos registrados
Mazo* consultaMazoMenorElixir(Mazo*& mazos) {
    Mazo* mejor = NULL;
    float menorPromedio = -1.0f;

    Mazo* temp = mazos;
    while (temp != NULL) {
        float promedio = calcularElixirPromedio(temp);
        if (mejor == NULL || promedio < menorPromedio) {
            menorPromedio = promedio;
            mejor = temp;
        }
        temp = temp->proximo;
    }

    if (mejor != NULL) {
        cout << "\n=== Mazo con menor elixir promedio ===" << endl;
        cout << "Nombre   : " << mejor->nombreMazo << endl;
        cout << "Promedio : " << menorPromedio << endl;
    } else {
        cout << "No hay mazos registrados." << endl;
    }
    return mejor;
}

/// @brief Obtiene la arena con más jugadores
/// @param arenas Puntero al inicio de la lista de arenas
/// @return puntero a la arena con más jugadores o NULL si no hay arenas registradas
Arena* consultaArenaMasJugadores(Arena*& arenas) {
    Arena* mejor = NULL;
    int maxJugadores = -1;

    Arena* temp = arenas;
    while (temp != NULL) {
        int n = contarJugadoresArena(temp);
        if (n > maxJugadores) {
            maxJugadores = n;
            mejor = temp;
        }
        temp = temp->proximo;
    }

    if (mejor != NULL) {
        int empate = 0;
        Arena* temp2 = arenas;
        while (temp2 != NULL) {
            if (contarJugadoresArena(temp2) == maxJugadores) {
                empate++;
            }
            temp2 = temp2->proximo;
        }

        cout << "\n=== Arena con mas jugadores ===" << endl;
        if (empate > 1) {
            cout << "Empate entre " << empate << " arenas (" << maxJugadores << " jugadores):" << endl;
            temp2 = arenas;
            while (temp2 != NULL) {
                if (contarJugadoresArena(temp2) == maxJugadores) {
                    cout << "  - " << temp2->nombreArena << endl;
                }
                temp2 = temp2->proximo;
            }
        } else {
            cout << "Nombre    : " << mejor->nombreArena << endl;
            cout << "Jugadores : " << maxJugadores << endl;
        }
    } else {
        cout << "No hay arenas registradas." << endl;
    }
    return mejor;
}

/// @brief Obtiene el jugador con más batallas ganadas
/// @param batallas Puntero al inicio de la lista de batallas
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @return puntero al jugador con más batallas ganadas o NULL si no hay jugadores registrados
Jugador* consultaJugadorMasBatallas(Batalla*& batallas, Jugador*& jugadores) {
    Jugador* mejor = NULL;
    int maxVictorias = -1;

    Jugador* temp = jugadores;
    while (temp != NULL) {
        int v = contarVictorias(batallas, temp->idJugador);
        if (v > maxVictorias) {
            maxVictorias = v;
            mejor = temp;
        }
        temp = temp->proximo;
    }

    if (mejor != NULL) {
        int empate = 0;
        Jugador* temp2 = jugadores;
        while (temp2 != NULL) {
            if (contarVictorias(batallas, temp2->idJugador) == maxVictorias) {
                empate++;
            }
            temp2 = temp2->proximo;
        }

        cout << "\n=== Jugador con mas batallas ganadas ===" << endl;
        if (empate > 1) {
            cout << "Empate entre " << empate << " jugadores (" << maxVictorias << " victorias):" << endl;
            temp2 = jugadores;
            while (temp2 != NULL) {
                if (contarVictorias(batallas, temp2->idJugador) == maxVictorias) {
                    cout << "  - " << temp2->nombreUsuario << endl;
                }
                temp2 = temp2->proximo;
            }
        } else {
            cout << "Nombre    : " << mejor->nombreUsuario << endl;
            cout << "Victorias : " << maxVictorias << endl;
        }
    } else {
        cout << "No hay jugadores registrados." << endl;
    }
    return mejor;
}

/// @brief Obtiene las batallas que se han jugado en una arena específica
/// @param batallas Puntero al inicio de la lista de batallas
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @param mazos Puntero al inicio de la lista de mazos
/// @param idArena ID de la arena
void consultaBatallasPorArena(Batalla*& batallas, Jugador*& jugadores, Mazo*& mazos, int idArena) {
    cout << "\n=== Batallas en arena ID " << idArena << " ===" << endl;

    if (batallas == NULL) {
        cout << "No hay batallas registradas." << endl;
        return;
    }

    bool encontrado = false;
    Batalla* temp = batallas;
    do {
        if (temp->idArena == idArena) {
            encontrado = true;
            cout << "Batalla #" << temp->idBatalla
                 << " | " << nombreJugador(jugadores, temp->idJugador1)
                 << " vs " << nombreJugador(jugadores, temp->idJugador2)
                 << " | Ganador: " << nombreJugador(jugadores, temp->ganador)
                 << " | Fecha: " << temp->fecha << endl;
        }
        temp = temp->proximo;
    } while (temp != batallas);

    if (!encontrado)
        cout << "No se encontraron batallas para esa arena." << endl;
}

/// @brief Obtiene los jugadores de un clan específico
/// @param clanes Puntero al inicio de la lista de clanes
/// @param idClan ID del clan
void consultaJugadoresPorClan(Clan*& clanes, int idClan) {
    cout << "\n=== Jugadores del clan ID " << idClan << " ===" << endl;

    Clan* clan = buscarClan(clanes, idClan);
    if (clan == NULL) {
        cout << "Clan no encontrado." << endl;
        return;
    }

    cout << "Clan: " << clan->nombreClan << endl;
    ListaJugadores* temp = clan->jugadores;
    if (temp == NULL) {
        cout << "Sin miembros." << endl;
        return;
    }
    while (temp != NULL) {
        cout << "  - " << temp->jugador->nombreUsuario << " (Trofeos: " << temp->jugador->trofeos << ")" << endl;
        temp = temp->proximo;
    }
}

/// @brief Obtiene las cartas legendarias
/// @param cartas Puntero al inicio de la lista de cartas
void consultaCartasLegendarias(Carta*& cartas) {
    cout << "\n=== Cartas Legendarias ===" << endl;
    bool encontrado = false;
    Carta* temp = cartas;
    while (temp != NULL) {
        if (temp->rareza == "Legendaria" || temp->rareza == "legendaria") {
            encontrado = true;
            cout << "  - " << temp->nombre << " | Elixir: " << temp->costoElixir << " | Tipo: " << temp->tipo << endl;
        }
        temp = temp->proximo;
    }
    if (!encontrado)
        cout << "No hay cartas legendarias." << endl;
}

/// @brief Obtiene los mazos de un jugador específico
/// @param mazos Puntero al inicio de la lista de mazos
/// @param jugadores Puntero al inicio de la lista de jugadores
/// @param idJugador ID del jugador
void consultaMazosPorJugador(Mazo*& mazos, Jugador*& jugadores, int idJugador) {
    cout << "\n=== Mazos del jugador ID " << idJugador << " ===" << endl;

    Jugador* j = buscarJugador(jugadores, idJugador);
    if (j == NULL) {
        cout << "Jugador no encontrado." << endl;
        return;
    }

    cout << "Jugador: " << j->nombreUsuario << endl;
    bool encontrado = false;
    Mazo* temp = mazos;
    while (temp != NULL) {
        if (temp->idJugador == idJugador) {
            encontrado = true;
            cout << "  - Mazo #" << temp->idMazo << ": " << temp->nombreMazo << " (" << temp->tipoMazo << ")" << " | Elixir prom: " << calcularElixirPromedio(temp) << endl;
        }
        temp = temp->proximo;
    }
    if (!encontrado)
        cout << "  Sin mazos registrados." << endl;
}

/*
Reportes
*/

/// @brief Genera un reporte detallado de las listas principales
/// @param cartas 
/// @param mazos 
/// @param jugadores 
/// @param clanes 
/// @param arenas 
/// @param batallas 
void reporteListasPrincipales(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {
    cout << "\nLISTA DE CARTAS" << endl;
    Carta* c = cartas;
    while (c != NULL) {
        cout << "[" << c->idCarta << "] " << c->nombre << " | " << c->rareza << " | " << c->tipo << " | Elixir: " << c->costoElixir << endl;
        c = c->proximo;
    }

    cout << "\nLISTA DE MAZOS" << endl;
    Mazo* m = mazos;
    while (m != NULL) {
        cout << "[" << m->idMazo << "] " << m->nombreMazo << " | Tipo: " << m->tipoMazo << " | Jugador ID: " << m->idJugador << endl;
        m = m->proximo;
    }

    cout << "\nLISTA DE JUGADORES" << endl;
    Jugador* j = jugadores;
    while (j != NULL) {
        cout << "[" << j->idJugador << "] " << j->nombreUsuario << " | Trofeos: " << j->trofeos << " | Nivel: " << j->nivelRey << endl;
        j = j->proximo;
    }

    cout << "\nLISTA DE CLANES" << endl;
    if (clanes != NULL) {
        Clan* cl = clanes;
        do {
            cout << "[" << cl->idClan << "] " << cl->nombreClan << " | Region: " << cl->region << " | Puntaje: " << cl->puntajeClan << endl;
            cl = cl->proximo;
        } while (cl != clanes);
    }

    cout << "\nLISTA DE ARENAS" << endl;
    Arena* a = arenas;
    while (a != NULL) {
        cout << "[" << a->idArena << "] " << a->nombreArena << " | Trofeos: " << a->trofeosMin << " - " << a->trofeosMax << endl;
        a = a->proximo;
    }

    cout << "\nLISTA DE BATALLAS" << endl;
    if (batallas != NULL) {
        Batalla* b = batallas;
        do {
            cout << "[" << b->idBatalla << "] " << "J1 ID:" << b->idJugador1 << " vs J2 ID:" << b->idJugador2 << " | Ganador ID: " << b->ganador << " | Arena ID: " << b->idArena << " | Fecha: " << b->fecha << endl;
            b = b->proximo;
        } while (b != batallas);
    }
}

/// @brief Genera un reporte detallado de los jugadores
/// @param jugadores 
/// @param arenas 
/// @param clanes 
/// @param mazos 
void reporteDetalladoJugadores(Jugador*& jugadores, Arena*& arenas, Clan*& clanes, Mazo*& mazos) {
    cout << "\nREPORTE DETALLADO DE JUGADORES" << endl;

    Jugador* j = jugadores;
    while (j != NULL) {
        cout << "\nJugador : " << j->nombreUsuario << " (ID: " << j->idJugador << ")" << endl;
        cout << "Nivel   : " << j->nivelRey << endl;
        cout << "Trofeos : " << j->trofeos << endl;

        Arena* a = buscarArena(arenas, j->idArena);
        cout << "Arena   : " << (a != NULL ? a->nombreArena : "Sin arena") << endl;

        Clan* cl = buscarClan(clanes, j->idClan);
        cout << "Clan    : " << (cl != NULL ? cl->nombreClan : "Sin clan") << endl;

        cout << "Mazos   :" << endl;
        MazosJugador* mj = j->mazos;
        if (mj == NULL) {
            cout << "  Sin mazos." << endl;
        } else {
            while (mj != NULL) {
                Mazo* mp = mj->mazos;
                cout << "  - " << mp->nombreMazo << " | Elixir prom: " << calcularElixirPromedio(mp) << endl;
                mj = mj->proximo;
            }
        }

        j = j->proximo;
    }
}

/// @brief Genera un reporte detallado de los mazos con sus cartas
/// @param mazos 
void reporteMazosConCartas(Mazo*& mazos) {
    cout << "\nREPORTE DE MAZOS CON CARTAS" << endl;

    Mazo* m = mazos;
    while (m != NULL) {
        cout << "\nMazo: " << m->nombreMazo << " (ID: " << m->idMazo << ")" << " | Tipo: " << m->tipoMazo << " | Jugador ID: " << m->idJugador << endl;
        cout << "Cartas:" << endl;

        ListaCartas* lc = m->listaCartas;
        int i = 1;
        while (lc != NULL) {
            cout << "  " << i++ << ". " << lc->carta->nombre << " | Elixir: " << lc->carta->costoElixir << " | " << lc->carta->rareza << endl;
            lc = lc->proximo;
        }

        m = m->proximo;
    }
}

/// @brief Genera un reporte detallado de los clanes con sus miembros
/// @param clanes 
void reporteClanesConMiembros(Clan*& clanes) {
    cout << "\nREPORTE DE CLANES CON MIEMBROS" << endl;

    if (clanes == NULL) {
        cout << "No hay clanes registrados." << endl;
        return;
    }

    Clan* cl = clanes;
    do {
        cout << "\nClan: " << cl->nombreClan << " (ID: " << cl->idClan << ")" << " | Region: " << cl->region << " | Puntaje: " << cl->puntajeClan << endl;

        ListaJugadores* lj = cl->jugadores;
        if (lj == NULL) {
            cout << "  Sin miembros." << endl;
        } else {
            while (lj != NULL) {
                cout << "  - " << lj->jugador->nombreUsuario << " (Trofeos: " << lj->jugador->trofeos << ")" << endl;
                lj = lj->proximo;
            }
        }

        cl = cl->proximo;
    } while (cl != clanes);
}

/// @brief Genera un reporte detallado de las arenas con sus jugadores
/// @param arenas 
void reporteArenasConJugadores(Arena*& arenas) {
    cout << "\nREPORTE DE ARENAS CON JUGADORES" << endl;

    Arena* a = arenas;
    while (a != NULL) {
        cout << "\nArena: " << a->nombreArena << " (ID: " << a->idArena << ")" << " | Trofeos: " << a->trofeosMin << " - " << a->trofeosMax << endl;

        MiembrosArena* ma = a->jugadores;
        if (ma == NULL) {
            cout << "  Sin jugadores." << endl;
        } else {
            while (ma != NULL) {
                cout << "  - " << ma->jugador->nombreUsuario << " (Trofeos: " << ma->jugador->trofeos << ")" << endl;
                ma = ma->proximo;
            }
        }

        a = a->proximo;
    }
}

/// @brief Genera un reporte detallado de las batallas
/// @param batallas 
/// @param jugadores 
/// @param mazos 
void reporteBatallas(Batalla*& batallas, Jugador*& jugadores, Mazo*& mazos) {
    cout << "\nREPORTE DE BATALLAS" << endl;

    if (batallas == NULL) {
        cout << "No hay batallas registradas." << endl;
        return;
    }

    Batalla* b = batallas;
    do {
        cout << "\nBatalla #" << b->idBatalla << " | Fecha: " << b->fecha << endl;
        cout << "  Jugador 1 : " << nombreJugador(jugadores, b->idJugador1) << " | Mazo: " << nombreMazo(mazos, b->idMazo1) << " | Coronas J1: " << b->coronasJ1 << endl;
        cout << "  Jugador 2 : " << nombreJugador(jugadores, b->idJugador2) << " | Mazo: " << nombreMazo(mazos, b->idMazo2) << " | Coronas J2: " << b->coronasJ2 << endl;
        cout << "  Ganador   : " << nombreJugador(jugadores, b->ganador) << " | Arena ID: " << b->idArena << " | Duracion: " << b->duracion << "s" << endl;
        b = b->proximo;
    } while (b != batallas);
}

/// @brief Genera un reporte detallado de las cartas por costo de elixir
/// @param cartas 
void reporteCartasPorElixir(Carta*& cartas) {
    cout << "\nREPORTE DE CARTAS POR COSTO DE ELIXIR" << endl;

    int n = 0;
    Carta* temp = cartas;
    while (temp != NULL) { n++; temp = temp->proximo; }

    if (n == 0) {
        cout << "No hay cartas registradas." << endl;
        return;
    }

    Carta** arr = new Carta*[n];
    temp = cartas;
    for (int i = 0; i < n; i++) {
        arr[i] = temp;
        temp = temp->proximo;
    }

    // Burbuja por costoElixir
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j]->costoElixir > arr[j+1]->costoElixir) {
                Carta* aux = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = aux;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << "Elixir " << arr[i]->costoElixir << " | " << arr[i]->nombre << " | " << arr[i]->rareza << " | " << arr[i]->tipo << endl;
    }

    delete[] arr;
}

/// @brief Genera un reporte detallado de los jugadores en orden alfabético
/// @param jugadores 
void reporteJugadoresAlfabetico(Jugador*& jugadores) {
    cout << "\nREPORTE DE JUGADORES (ORDEN ALFABETICO)" << endl;

    Jugador* j = jugadores;
    while (j != NULL) {
        cout << j->nombreUsuario
             << " | Trofeos: " << j->trofeos
             << " | Nivel: " << j->nivelRey << endl;
        j = j->proximo;
    }
}

/// @brief Genera un reporte detallado de las batallas ganadas por jugador
/// @param batallas 
/// @param jugadores 
void reporteBatallasPorJugador(Batalla*& batallas, Jugador*& jugadores) {
    cout << "\nREPORTE DE BATALLAS GANADAS POR JUGADOR" << endl;

    Jugador* j = jugadores;
    while (j != NULL) {
        int victorias = contarVictorias(batallas, j->idJugador);
        cout << j->nombreUsuario << " : " << victorias << " victorias" << endl;
        j = j->proximo;
    }
}

/// @brief Carga los datos iniciales para el sistema
/// @param cartas 
/// @param mazos 
/// @param jugadores 
/// @param jugadoresTail 
/// @param clanes 
/// @param arenas 
/// @param batallas 
void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Jugador*& jugadoresTail, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {

    //Arenas
    agregarArena(arenas, 1,  "Plaza Limon",               0,   299);
    agregarArena(arenas, 2,  "Soda Tapia",               300,  599);
    agregarArena(arenas, 3,  "Crema Especial",           600,  999);
    agregarArena(arenas, 4,  "Santiago Bernabeu",       1000, 1399);
    agregarArena(arenas, 5,  "Plaza Real",              1400, 1799);
    agregarArena(arenas, 6,  "Rosales",                 1800, 2199);
    agregarArena(arenas, 7,  "Zona Franca",             2200, 2599);
    agregarArena(arenas, 8,  "Cerro de la Muerte",      2600, 2999);
    agregarArena(arenas, 9,  "Fondo de bikini",         3000, 3399);
    agregarArena(arenas, 10, "Super Mario",             3400, 3999);
    agregarArena(arenas, 11, "Parque Juan Santamaria",  4000, 4999);
    agregarArena(arenas, 12, "Estadio Morera Soto",     5000, 9999);

    //Clanes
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

    //Cartas
    agregarCarta(cartas,  1, "Caballero",              "Comun",      "Tropa",    3, 150, 1000);
    agregarCarta(cartas,  2, "Arqueras",               "Comun",      "Tropa",    3,  90,  340);
    agregarCarta(cartas,  3, "Duendes",                "Comun",      "Tropa",    2,  80,  290);
    agregarCarta(cartas,  4, "Gigante",                "Raro",       "Tropa",    5, 126, 3000);
    agregarCarta(cartas,  5, "Esbirros",               "Comun",      "Tropa",    3,  90,  320);
    agregarCarta(cartas,  6, "Ejercito de Esqueletos", "Epico",      "Tropa",    3,  67,  135);
    agregarCarta(cartas,  7, "Valquiria",              "Raro",       "Tropa",    4, 196,  960);
    agregarCarta(cartas,  8, "Mosquetera",             "Raro",       "Tropa",    4, 200,  720);
    agregarCarta(cartas,  9, "PEKKA",                  "Epico",      "Tropa",    7, 600, 3300);
    agregarCarta(cartas, 10, "Baby Dragon",            "Epico",      "Tropa",    4, 156, 1400);
    agregarCarta(cartas, 11, "Bola de fuego",          "Raro",       "Hechizo",  4, 330,    1);
    agregarCarta(cartas, 12, "Rayo",                   "Epico",      "Hechizo",  6, 600,    1);
    agregarCarta(cartas, 13, "Zap",                    "Comun",      "Hechizo",  2, 160,    1);
    agregarCarta(cartas, 14, "Flechas",                "Comun",      "Hechizo",  3, 112,    1);
    agregarCarta(cartas, 15, "Hielo",                  "Epico",      "Hechizo",  4,   0,    1);
    agregarCarta(cartas, 16, "Torre Infernal",         "Raro",       "Edificio", 5, 100, 1200);
    agregarCarta(cartas, 17, "Canon",                  "Comun",      "Edificio", 3, 180,  600);
    agregarCarta(cartas, 18, "Torre Tesla",            "Comun",      "Edificio", 4, 176,  800);
    agregarCarta(cartas, 19, "Megacaballero",          "Legendaria", "Tropa",    7, 480, 3000);
    agregarCarta(cartas, 20, "Chispitas",              "Legendaria", "Tropa",    6, 700, 1100);
    agregarCarta(cartas, 21, "Lenador",                "Legendaria", "Tropa",    4, 280,  960);
    agregarCarta(cartas, 22, "Minero",                 "Legendaria", "Tropa",    3, 150, 1000);
    agregarCarta(cartas, 23, "Cementerio",             "Legendaria", "Hechizo",  5,  67,    1);
    agregarCarta(cartas, 24, "Mago de Hielo",          "Legendaria", "Tropa",    3,  80,  640);

    //Jugadores
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  1, "Laura_Fernandez",  13, 4200, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  2, "Rodrigo_Chaves",   11, 1500, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  3, "JDULATE",          12, 2300, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  4, "rgsdan",           10,  950, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  5, "Tfue",              9,  450, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  6, "SurgicalGoblin",   14, 4300, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  7, "TheGrefg",         11, 2280, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  8, "CR7",              12, 3150, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas,  9, "Messi",            10,  980, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas, 10, "QWERTYNSON",       13, 4250, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas, 11, "LaCabra7",          8,  460, 0, 0);
    agregarJugador(jugadores, jugadoresTail, clanes, arenas, 12, "Ronaldo_Cisneros", 11, 1520, 0, 0);

    //Asignar jugadores a arenas y clanes
    for (int i = 1; i <= 12; i++) {
        Jugador* j = buscarJugador(jugadores, i);
        if (j) {
            Arena* tempA = arenas;
            while (tempA) {
                if (j->trofeos >= tempA->trofeosMin && j->trofeos <= tempA->trofeosMax) {
                    agregarJugadorAArena(tempA, j);
                    break;
                }
                tempA = tempA->proximo;
            }
            int clanId = (i % 10) + 1;
            Clan* c = buscarClan(clanes, clanId);
            if (c) agregarJugadorAClan(c, j);
        }
    }

    //Mazos y cartas en mazos
    int cartasMazo[12][8] = {
        {19, 11,  1,  2, 13, 17,  7,  9},
        {16, 12,  4,  8, 14, 18,  5, 10},
        {22,  3, 13, 17,  2,  5, 14, 24},
        { 9,  4,  7, 11,  1,  2, 18, 14},
        { 3, 13, 22, 14,  1, 17,  5,  2},
        {15, 16,  8,  4, 12,  7, 10, 14},
        {21,  1, 11,  2, 13,  3, 17,  5},
        {23, 16,  4, 12,  8,  7, 14, 18},
        {17, 18,  1,  7,  2, 13, 14,  4},
        {20,  9, 12,  4,  8, 11,  7, 14},
        { 3, 13, 22,  2,  1, 14, 17,  5},
        {12, 16,  8,  4,  7, 11, 18, 14}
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

    //Batallas
    agregarBatalla(batallas, jugadores, mazos, arenas,  1,  1, 10,  1, 10,  1, 245, 11, "2026-01-10");
    agregarBatalla(batallas, jugadores, mazos, arenas,  2,  1,  6,  1,  6,  6, 198, 11, "2026-01-15");
    agregarBatalla(batallas, jugadores, mazos, arenas,  3,  3,  7,  3,  7,  3, 280,  7, "2026-01-20");
    agregarBatalla(batallas, jugadores, mazos, arenas,  4,  2, 12,  2, 12, 12, 210,  5, "2026-02-01");
    agregarBatalla(batallas, jugadores, mazos, arenas,  5,  4,  9,  4,  9,  4, 175,  3, "2026-02-05");
    agregarBatalla(batallas, jugadores, mazos, arenas,  6,  5, 11,  5, 11,  5, 190,  2, "2026-02-10");
    agregarBatalla(batallas, jugadores, mazos, arenas,  7,  3,  7,  3,  7,  7, 300,  7, "2026-02-15");
    agregarBatalla(batallas, jugadores, mazos, arenas,  8,  2, 12,  2, 12,  2, 220,  5, "2026-02-20");
    agregarBatalla(batallas, jugadores, mazos, arenas,  9,  4,  9,  4,  9,  9, 195,  3, "2026-03-01");
    agregarBatalla(batallas, jugadores, mazos, arenas, 10,  5, 11,  5, 11, 11, 205,  2, "2026-03-05");
}
