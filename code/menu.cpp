#include "estructuras.h"
#include "listas.h"
#include "logica.h"
#include "menu.h"
#include <iostream>
#include <limits>

using namespace std;

//utilidades (limpiar buffer, pausar, leer opcion)
//limpiamos para que no se vea feo por el /n que sobra
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
//esto es para que el usuario pueda leer el resultado antes de que se borre la pantalla
void pausar() {
    cout << "\nDoble enter para continuar...";
    limpiarBuffer();
    cin.get();
}
//aqui leo la opcion y me fijo si es una opcion validaS
int leerOpcion(int min, int max) {
    int op;
    while (true) {
        cout << ">> ";
        if (cin >> op && op >= min && op <= max) {
            limpiarBuffer();
            return op;
        }
        cin.clear();
        limpiarBuffer();
        cout << "Opcion invalida: ";
    }
}

void avisoIds() {
    cout << "\nNota: todos los IDs deben ser numeros positivos y deben existir.\n"
         << "No referenciar clanes, arenas, jugadores, mazos o cartas que no existan.\n";
}

//submenu del mantenimiento siguiendo CRUD
void menuCartas(Carta*& cartas) {
    int op;
    do {
        cout << "\n-- Cartas --\n";
        cout << "1. Agregar\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 4);

        if (op == 1) {
            avisoIds();
            int id, elixir, danno, vida;
            string nombre, rareza, tipo;
            cout << "ID: ";       cin >> id;        limpiarBuffer();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Rareza: ";   getline(cin, rareza);
            cout << "Tipo: ";     getline(cin, tipo);
            cout << "Elixir: ";   cin >> elixir;
            cout << "Danno: ";    cin >> danno;
            cout << "Vida: ";     cin >> vida;      limpiarBuffer();
            if (agregarCarta(cartas, id, nombre, rareza, tipo, elixir, danno, vida))
                cout << "Carta agregada.\n";
            else
                cout << "Error: ID ya existe.\n";

        } else if (op == 2) {
            avisoIds();
            int id, elixir, danno, vida;
            string nombre, rareza, tipo;
            cout << "ID: ";           cin >> id;    limpiarBuffer();
            cout << "Nuevo nombre: "; getline(cin, nombre);
            cout << "Nueva rareza: "; getline(cin, rareza);
            cout << "Nuevo tipo: ";   getline(cin, tipo);
            cout << "Elixir: ";       cin >> elixir;
            cout << "Danno: ";        cin >> danno;
            cout << "Vida: ";         cin >> vida;  limpiarBuffer();
            if (modificarCarta(cartas, id, nombre, rareza, tipo, elixir, danno, vida))
                cout << "Carta modificada.\n";
            else
                cout << "Carta no encontrada.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarCarta(cartas, id))
                cout << "Carta eliminada.\n";
            else
                cout << "Carta no encontrada.\n";

        } else if (op == 4) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Carta* c = buscarCarta(cartas, id);
            if (c != NULL) {
                cout << "Nombre : " << c->nombre      << "\n";
                cout << "Rareza : " << c->rareza      << "\n";
                cout << "Tipo   : " << c->tipo        << "\n";
                cout << "Elixir : " << c->costoElixir << "\n";
            } else {
                cout << "Carta no encontrada.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu de mazos
void menuMazos(Mazo*& mazos, Jugador*& jugadores, Carta*& cartas) {
    int op;
    do {
        cout << "\n-- Mazos --\n";
        cout << "1. Crear\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Agregar carta\n";
        cout << "5. Eliminar carta\n";
        cout << "6. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 6);

        if (op == 1) {
            avisoIds();
            int idMazo, idJugador;
            string nombre, tipo;
            cout << "ID mazo: ";    cin >> idMazo;    limpiarBuffer();
            cout << "ID jugador: "; cin >> idJugador; limpiarBuffer();
            cout << "Nombre: ";     getline(cin, nombre);
            cout << "Tipo: ";       getline(cin, tipo);
            Jugador* j = buscarJugador(jugadores, idJugador);
            if (j == NULL)
                cout << "Jugador no encontrado.\n";
            else if (crearMazo(mazos, j, idMazo, nombre, tipo, idJugador))
                cout << "Mazo creado.\n";
            else
                cout << "Error: ID ya existe o mazo lleno.\n";

        } else if (op == 2) {
            avisoIds();
            int idMazo, idJugador;
            string nombre, tipo;
            cout << "ID mazo: ";    cin >> idMazo;    limpiarBuffer();
            cout << "Nuevo nombre: "; getline(cin, nombre);
            cout << "Nuevo tipo: ";   getline(cin, tipo);
            cout << "ID jugador: ";   cin >> idJugador; limpiarBuffer();
            if (modificarMazo(mazos, idMazo, nombre, tipo, idJugador))
                cout << "Mazo modificado.\n";
            else
                cout << "Mazo no encontrado.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarMazo(mazos, jugadores, id))
                cout << "Mazo eliminado.\n";
            else
                cout << "Mazo no encontrado.\n";

        } else if (op == 4) {
            avisoIds();
            int idMazo, idCarta;
            cout << "ID mazo: ";  cin >> idMazo;  limpiarBuffer();
            cout << "ID carta: "; cin >> idCarta; limpiarBuffer();
            Mazo*  m = buscarMazo(mazos, idMazo);
            Carta* c = buscarCarta(cartas, idCarta);
            if (m == NULL)       cout << "Mazo no encontrado.\n";
            else if (c == NULL)  cout << "Carta no encontrada.\n";
            else if (agregarCartaAMazo(m, c))
                cout << "Carta agregada al mazo.\n";
            else
                cout << "Error: mazo lleno o carta repetida.\n";

        } else if (op == 5) {
            avisoIds();
            int idMazo, idCarta;
            cout << "ID mazo: ";  cin >> idMazo;  limpiarBuffer();
            cout << "ID carta: "; cin >> idCarta; limpiarBuffer();
            Mazo*  m = buscarMazo(mazos, idMazo);
            Carta* c = buscarCarta(cartas, idCarta);
            if (m == NULL)       cout << "Mazo no encontrado.\n";
            else if (c == NULL)  cout << "Carta no encontrada.\n";
            else if (eliminarCartaDeMazo(m, c))
                cout << "Carta eliminada del mazo.\n";
            else
                cout << "Carta no estaba en ese mazo.\n";

        } else if (op == 6) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Mazo* m = buscarMazo(mazos, id);
            if (m != NULL) {
                cout << "Nombre  : " << m->nombreMazo          << "\n";
                cout << "Tipo    : " << m->tipoMazo            << "\n";
                cout << "Jugador : " << m->idJugador           << "\n";
                cout << "Cartas  : " << contarCartaEnMazo(m)   << "\n";
            } else {
                cout << "Mazo no encontrado.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu de jugadores
void menuJugadores(Jugador*& jugadores, Jugador*& jugadoresTail, Arena*& arenas, Clan*& clanes) {
    int op;
    do {
        cout << "\n-- Jugadores --\n";
        cout << "1. Agregar\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 4);

        if (op == 1) {
            avisoIds();
            int id, nivel, trofeos, idArena, idClan;
            string nombre;
            cout << "ID: ";       cin >> id;      limpiarBuffer();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Nivel: ";    cin >> nivel;
            cout << "Trofeos: ";  cin >> trofeos;
            cout << "ID arena: "; cin >> idArena;
            cout << "ID clan: ";  cin >> idClan;  limpiarBuffer();
            if (agregarJugador(jugadores, jugadoresTail, clanes, arenas, id, nombre, nivel, trofeos, idArena, idClan)) {
                cout << "Jugador agregado.\n";
            } else {
                cout << "Error: ID ya existe.\n";
            }

        } else if (op == 2) {
            avisoIds();
            int id, nivel, trofeos;
            string nombre;
            cout << "ID: ";       cin >> id;      limpiarBuffer();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Nivel: ";    cin >> nivel;
            cout << "Trofeos: ";  cin >> trofeos; limpiarBuffer();
            if (modificarJugador(jugadores, id, nombre, nivel, trofeos))
                cout << "Jugador modificado.\n";
            else
                cout << "Jugador no encontrado.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarJugador(jugadores, jugadoresTail, id))
                cout << "Jugador eliminado.\n";
            else
                cout << "Jugador no encontrado.\n";

        } else if (op == 4) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Jugador* j = buscarJugador(jugadores, id);
            if (j != NULL) {
                cout << "Nombre  : " << j->nombreUsuario << "\n";
                cout << "Nivel   : " << j->nivelRey      << "\n";
                cout << "Trofeos : " << j->trofeos       << "\n";
                cout << "Arena   : " << j->idArena       << "\n";
                cout << "Clan    : " << j->idClan        << "\n";
            } else {
                cout << "Jugador no encontrado.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu de clanes
void menuClanes(Clan*& clanes, Jugador*& jugadores) {
    int op;
    do {
        cout << "\n-- Clanes --\n";
        cout << "1. Crear\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Agregar jugador\n";
        cout << "5. Eliminar jugador\n";
        cout << "6. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 6);

        if (op == 1) {
            avisoIds();
            int id, miembros, puntaje;
            string nombre, region;
            cout << "ID: ";       cin >> id;       limpiarBuffer();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Region: ";   getline(cin, region);
            cout << "Miembros: "; cin >> miembros;
            cout << "Puntaje: ";  cin >> puntaje;  limpiarBuffer();
            if (crearClan(clanes, id, nombre, region, miembros, puntaje))
                cout << "Clan creado.\n";
            else
                cout << "Error: ID ya existe.\n";

        } else if (op == 2) {
            avisoIds();
            int id, miembros, puntaje;
            string nombre, region;
            cout << "ID: ";       cin >> id;       limpiarBuffer();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Region: ";   getline(cin, region);
            cout << "Miembros: "; cin >> miembros;
            cout << "Puntaje: ";  cin >> puntaje;  limpiarBuffer();
            if (modificarClan(clanes, id, nombre, region, miembros, puntaje))
                cout << "Clan modificado.\n";
            else
                cout << "Clan no encontrado.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarClan(clanes, id))
                cout << "Clan eliminado.\n";
            else
                cout << "Clan no encontrado.\n";

        } else if (op == 4) {
            avisoIds();
            int idClan, idJugador;
            cout << "ID clan: ";    cin >> idClan;    limpiarBuffer();
            cout << "ID jugador: "; cin >> idJugador; limpiarBuffer();
            Clan*    c = buscarClan(clanes, idClan);
            Jugador* j = buscarJugador(jugadores, idJugador);
            if (c == NULL)      cout << "Clan no encontrado.\n";
            else if (j == NULL) cout << "Jugador no encontrado.\n";
            else if (agregarJugadorAClan(c, j))
                cout << "Jugador agregado al clan.\n";
            else
                cout << "El jugador ya esta en ese clan.\n";

        } else if (op == 5) {
            avisoIds();
            int idClan, idJugador;
            cout << "ID clan: ";    cin >> idClan;    limpiarBuffer();
            cout << "ID jugador: "; cin >> idJugador; limpiarBuffer();
            Clan*    c = buscarClan(clanes, idClan);
            Jugador* j = buscarJugador(jugadores, idJugador);
            if (c == NULL)      cout << "Clan no encontrado.\n";
            else if (j == NULL) cout << "Jugador no encontrado.\n";
            else if (eliminarJugadorDeClan(c, j))
                cout << "Jugador removido del clan.\n";
            else
                cout << "Jugador no estaba en ese clan.\n";

        } else if (op == 6) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Clan* c = buscarClan(clanes, id);
            if (c != NULL) {
                cout << "Nombre  : " << c->nombreClan  << "\n";
                cout << "Region  : " << c->region      << "\n";
                cout << "Puntaje : " << c->puntajeClan << "\n";
            } else {
                cout << "Clan no encontrado.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu de arenas
void menuArenas(Arena*& arenas, Jugador*& jugadores) {
    int op;
    do {
        cout << "\n-- Arenas --\n";
        cout << "1. Agregar\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Agregar jugador\n";
        cout << "5. Eliminar jugador\n";
        cout << "6. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 6);

        if (op == 1) {
            avisoIds();
            int id, tmin, tmax;
            string nombre;
            cout << "ID: ";          cin >> id;   limpiarBuffer();
            cout << "Nombre: ";      getline(cin, nombre);
            cout << "Trofeos min: "; cin >> tmin;
            cout << "Trofeos max: "; cin >> tmax; limpiarBuffer();
            if (agregarArena(arenas, id, nombre, tmin, tmax))
                cout << "Arena agregada.\n";
            else
                cout << "Error: ID ya existe.\n";

        } else if (op == 2) {
            avisoIds();
            int id, tmin, tmax;
            string nombre;
            cout << "ID: ";          cin >> id;   limpiarBuffer();
            cout << "Nuevo nombre: "; getline(cin, nombre);
            cout << "Trofeos min: ";  cin >> tmin;
            cout << "Trofeos max: ";  cin >> tmax; limpiarBuffer();
            if (modificarArena(arenas, id, nombre, tmin, tmax))
                cout << "Arena modificada.\n";
            else
                cout << "Arena no encontrada.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarArena(arenas, id))
                cout << "Arena eliminada.\n";
            else
                cout << "Arena no encontrada.\n";

        } else if (op == 4) {
            avisoIds();
            int idArena, idJugador;
            cout << "ID arena: ";   cin >> idArena;   limpiarBuffer();
            cout << "ID jugador: "; cin >> idJugador; limpiarBuffer();
            Arena*   a = buscarArena(arenas, idArena);
            Jugador* j = buscarJugador(jugadores, idJugador);
            if (a == NULL)      cout << "Arena no encontrada.\n";
            else if (j == NULL) cout << "Jugador no encontrado.\n";
            else if (agregarJugadorAArena(a, j))
                cout << "Jugador agregado a la arena.\n";
            else
                cout << "No se pudo agregar.\n";

        } else if (op == 5) {
            avisoIds();
            int idArena, idJugador;
            cout << "ID arena: ";   cin >> idArena;   limpiarBuffer();
            cout << "ID jugador: "; cin >> idJugador; limpiarBuffer();
            Arena*   a = buscarArena(arenas, idArena);
            Jugador* j = buscarJugador(jugadores, idJugador);
            if (a == NULL)      cout << "Arena no encontrada.\n";
            else if (j == NULL) cout << "Jugador no encontrado.\n";
            else if (eliminarJugadorDeArena(a, j))
                cout << "Jugador removido de la arena.\n";
            else
                cout << "Jugador no estaba en esa arena.\n";

        } else if (op == 6) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Arena* a = buscarArena(arenas, id);
            if (a != NULL) {
                cout << "Nombre : " << a->nombreArena << "\n";
                cout << "Min    : " << a->trofeosMin  << "\n";
                cout << "Max    : " << a->trofeosMax  << "\n";
            } else {
                cout << "Arena no encontrada.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu de batallas
void menuBatallas(Batalla*& batallas, Jugador*& jugadores, Mazo*& mazos, Arena*& arenas) {
    int op;
    do {
        cout << "\n-- Batallas --\n";
        cout << "1. Registrar\n";
        cout << "2. Modificar\n";
        cout << "3. Eliminar\n";
        cout << "4. Buscar\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 4);

        if (op == 1 || op == 2) {
            avisoIds();
            int id, j1, j2, m1, m2, ganador, duracion, idArena;
            string fecha;
            cout << "ID batalla: ";  cin >> id;       limpiarBuffer();
            cout << "ID jugador 1: "; cin >> j1;      limpiarBuffer();
            cout << "ID jugador 2: "; cin >> j2;      limpiarBuffer();
            cout << "ID mazo 1: ";   cin >> m1;       limpiarBuffer();
            cout << "ID mazo 2: ";   cin >> m2;       limpiarBuffer();
            cout << "ID ganador: ";  cin >> ganador;  limpiarBuffer();
            cout << "Duracion(s): "; cin >> duracion; limpiarBuffer();
            cout << "ID arena: ";    cin >> idArena;  limpiarBuffer();
            cout << "Fecha: ";       getline(cin, fecha);

            bool ok;
            if (op == 1)
                ok = agregarBatalla(batallas, jugadores, mazos, arenas, id, j1, j2, m1, m2, ganador, duracion, idArena, fecha);
            else
                ok = modificarBatalla(batallas, jugadores, mazos, arenas, id, j1, j2, m1, m2, ganador, duracion, idArena, fecha);

            if (ok)
                cout << (op == 1 ? "Batalla registrada.\n" : "Batalla modificada.\n");
            else
                cout << "Error: verifica los IDs.\n";

        } else if (op == 3) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            if (eliminarBatalla(batallas, id))
                cout << "Batalla eliminada.\n";
            else
                cout << "Batalla no encontrada.\n";

        } else if (op == 4) {
            avisoIds();
            int id;
            cout << "ID: "; cin >> id; limpiarBuffer();
            Batalla* b = buscarBatalla(batallas, id);
            if (b != NULL) {
                cout << "Jugador 1 : " << b->idJugador1 << "\n";
                cout << "Jugador 2 : " << b->idJugador2 << "\n";
                cout << "Ganador   : " << b->ganador    << "\n";
                cout << "Arena     : " << b->idArena    << "\n";
                cout << "Fecha     : " << b->fecha      << "\n";
            } else {
                cout << "Batalla no encontrada.\n";
            }
        }

        if (op != 0) pausar();
    } while (op != 0);
}

//Menu de mantenimiento
void menuMantenimiento(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Jugador*& jugadoresTail, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {
    int op;
    do {
        cout << "\n--Que carta deseas modificar?--\n";
        cout << "1. Cartas\n";
        cout << "2. Mazos\n";
        cout << "3. Jugadores\n";
        cout << "4. Clanes\n";
        cout << "5. Arenas\n";
        cout << "6. Batallas\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 6);

        if      (op == 1) menuCartas(cartas);
        else if (op == 2) menuMazos(mazos, jugadores, cartas);
        else if (op == 3) menuJugadores(jugadores, jugadoresTail, arenas, clanes);
        else if (op == 4) menuClanes(clanes, jugadores);
        else if (op == 5) menuArenas(arenas, jugadores);
        else if (op == 6) menuBatallas(batallas, jugadores, mazos, arenas);
    } while (op != 0);
}

// Menu de consultas
void menuConsultas(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {
    int op;
    do {
        cout << "\n-- Consultas --\n";
        cout << "1.  Carta mas utilizada\n";
        cout << "2.  Jugador con mas trofeos\n";
        cout << "3.  Clan con mas miembros\n";
        cout << "4.  Mazo con menor elixir promedio\n";
        cout << "5.  Arena con mas jugadores\n";
        cout << "6.  Jugador con mas batallas ganadas\n";
        cout << "7.  Batallas en una arena\n";
        cout << "8.  Jugadores de un clan\n";
        cout << "9.  Cartas legendarias\n";
        cout << "10. Mazos de un jugador\n";
        cout << "0.  Volver\n";
        op = leerOpcion(0, 10);

        if      (op == 1) consultaCartaMasUtilizada(mazos, cartas);
        else if (op == 2) consultaJugadorMasTrofeos(jugadores);
        else if (op == 3) consultaClanMasMiembros(clanes);
        else if (op == 4) consultaMazoMenorElixir(mazos);
        else if (op == 5) consultaArenaMasJugadores(arenas);
        else if (op == 6) consultaJugadorMasBatallas(batallas, jugadores);
        else if (op == 7) {
            avisoIds();
            int id; cout << "ID arena: ";   cin >> id; limpiarBuffer();
            consultaBatallasPorArena(batallas, jugadores, mazos, id);
        }
        else if (op == 8) {
            avisoIds();
            int id; cout << "ID clan: ";    cin >> id; limpiarBuffer();
            consultaJugadoresPorClan(clanes, id);
        }
        else if (op == 9) consultaCartasLegendarias(cartas);
        else if (op == 10) {
            avisoIds();
            int id; cout << "ID jugador: "; cin >> id; limpiarBuffer();
            consultaMazosPorJugador(mazos, jugadores, id);
        }

        if (op != 0) pausar();
    } while (op != 0);
}

//Menu de los reportes
void menuReportes(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {
    int op;
    do {
        cout << "\n-- Reportes --\n";
        cout << "1. Todas las listas\n";
        cout << "2. Jugadores detallado\n";
        cout << "3. Mazos con cartas\n";
        cout << "4. Clanes con miembros\n";
        cout << "5. Arenas con jugadores\n";
        cout << "6. Batallas\n";
        cout << "7. Cartas por elixir\n";
        cout << "8. Jugadores alfabetico\n";
        cout << "9. Victorias por jugador\n";
        cout << "0. Volver\n";
        op = leerOpcion(0, 9);

        if      (op == 1) reporteListasPrincipales(cartas, mazos, jugadores, clanes, arenas, batallas);
        else if (op == 2) reporteDetalladoJugadores(jugadores, arenas, clanes, mazos);
        else if (op == 3) reporteMazosConCartas(mazos);
        else if (op == 4) reporteClanesConMiembros(clanes);
        else if (op == 5) reporteArenasConJugadores(arenas);
        else if (op == 6) reporteBatallas(batallas, jugadores, mazos);
        else if (op == 7) reporteCartasPorElixir(cartas);
        else if (op == 8) reporteJugadoresAlfabetico(jugadores);
        else if (op == 9) reporteBatallasPorJugador(batallas, jugadores);

        if (op != 0) pausar();
    } while (op != 0);
}

// Menu principal
void menuPrincipal(Carta*& cartas, Mazo*& mazos, Jugador*& jugadores, Jugador*& jugadoresTail, Clan*& clanes, Arena*& arenas, Batalla*& batallas) {
    int op;
    bool datosQuemados = false;
    do {
        cout << "\n=== Clash Royale ===\n";
        cout << "Para registrar una nueva batalla: Mantenimiento > Batallas > Registrar.\n";
        cout << "1. Mantenimiento\n";
        cout << "2. Consultas\n";
        cout << "3. Reportes\n";
        cout << "4. Cargar datos iniciales\n";
        cout << "0. Salir\n";
        op = leerOpcion(0, 4);

        if      (op == 1) menuMantenimiento(cartas, mazos, jugadores, jugadoresTail, clanes, arenas, batallas);
        else if (op == 2) menuConsultas(cartas, mazos, jugadores, clanes, arenas, batallas);
        else if (op == 3) menuReportes(cartas, mazos, jugadores, clanes, arenas, batallas);
        else if (op == 4) {
            if (datosQuemados) {
                cout << "Los datos ya fueron cargados.\n";
            } else {
                cargarDatosIniciales(cartas, mazos, jugadores, jugadoresTail, clanes, arenas, batallas);
                datosQuemados = true;
                cout << "Datos cargados.\n";
            }
            pausar();
        }
    } while (op != 0);

    cout << "Gracias profe favorita!.\n";
}
