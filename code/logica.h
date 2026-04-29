#ifndef LOGICA_H
#define LOGICA_H
#include "estructuras.h"
#include "listas.h"
#include <string>
 
using namespace std;
 
//Carga de Datos
 
/// @brief Cargamos todos los datos necesarios
void cargarDatosIniciales(Carta*& cartas, Mazo*& mazos,
                          Jugador*& jugadores, Jugador*& jugadoresTail,
                          Clan*& clanes, Arena*& arenas, Batalla*& batallas);
 
//logica de la batalla
 
/// @brief Resultado de una simulación de batalla
struct ResultadoBatalla {
    int idGanador;
    int coronasGanador;
    int coronasPerdedor;
    int duracion;
    int elixirTotalMazo1;
    int elixirTotalMazo2;
    float elixirPromedioMazo1;
    float elixirPromedioMazo2;
    string tipoPredominanteMazo1;
    string tipoPredominanteMazo2;
};
 
/// @brief Calcula el elixir total de un mazo
int calcularElixirTotal(Mazo*& mazo);
 
/// @brief Calcula el elixir promedio de un mazo
float calcularElixirPromedio(Mazo*& mazo);
 

/// @brief Simula una batalla entre dos jugadores y retorna el resultado
bool simularBatalla(Jugador*& jugadores, Mazo*& mazos, Arena*& arenas,
                    int idJugador1, int idJugador2,
                    int idMazo1, int idMazo2, int idArena,
                    ResultadoBatalla& resultado);
 
#endif 
