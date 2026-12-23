#include "mapa.h"

/**
 * @brief Crea nodos vacios del mapa
 * 
 * @param n cantidad de nodos a crear
 * @return map mapa actualizado
 */
map create_map(int n) 
{
    if (n <= 0) return 0;

    map new_map = malloc(sizeof(graph_map));
    if (new_map == NULL) return 0;

    new_map->n = n;
    new_map->matrix = malloc(n * sizeof *new_map->matrix);

    for (int i = 0; i < n; i++)
    {
        new_map->matrix[i] = calloc(new_map->n, sizeof(int));
    }
    
    return new_map;
}

/**
 * @brief 
 * 
 * @param m 
 * @param from 
 * @param to 
 * @return map 
 */
map add_edges(map m, int from, int to)
{
    
}
