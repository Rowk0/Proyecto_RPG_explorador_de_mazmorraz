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
map add_edges(map m, habitacion hab[], int id_from, int id_to);
map remove_edges(map m, habitacion hab[], int id_from, int id_to);
map add_hab(map m, int add);
map remove_hab(map m, int remove); 
void print_map(map m, habitacion hab[]);
void print_neighbours(map m, habitacion hab[], int id_node);
void map_bfs();
void map_dfs();
int index_to_id(habitacion hab[], int index);
int id_to_index(habitacion hab[], int id);

#endif