#ifndef MAPA_H
#define MAPA_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Grafo por matriz de adyacencia
 * 
 */
typedef struct 
{
    int **matrix; 
    int n;
} graph_map;

typedef graph_map *map;/** puntero a la estructura graph_map */

//====================
//FUNCIONES DEL MAPA
//====================
map create_map(int n);
map add_edges();
void add_hab();
void remove_hab();
void add_edge();
void remove_edge();
int is_hab_empty();
void map_bfs();
void map_dfs();
void print_map();

#endif