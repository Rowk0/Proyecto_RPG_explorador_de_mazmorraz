#include "mapa.h"

map create_map(int n) 
{
    if (n <= 0) return 0;

    map new_map = malloc(sizeof(graph_map));
    new_map->n = n;
    new_map->matrix = malloc(n * sizeof *new_map->matrix);

    for (int i = 0; i < n; i++)
    {
        new_map->matrix[i] = calloc(new_map->n, sizeof(int));
    }
    
    return new_map;
}