#ifndef MAPA_H
#define MAPA_H

#include <stdio.h>
#include <stdlib.h>
#include "habitaciones.h"

/**
 * @brief Grafo por matriz de adyacencia
 * 
 */
struct graph_map
{
    int **matrix; 
    int n;
};

typedef struct graph_map *map;/** puntero a la estructura graph_map */

//====================
//FUNCIONES DEL MAPA
//====================
map create_map(int n);
map add_edges(map m, int from, int to);
map remove_hab(map m, int index);
int is_hab_empty();
void map_bfs();
void map_dfs();
void print_map(map m);
int index_to_id(map m, habitacion hab[], int index);

#endif