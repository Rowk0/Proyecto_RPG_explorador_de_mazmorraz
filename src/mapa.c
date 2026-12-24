#include "mapa.h"

/**
 * @brief Crea nodos vacios del mapa
 * 
 * @param n cantidad de nodos a crear
 * @return map mapa actualizado
 */
map create_map(int n) 
{
    if (n <= 0) return NULL;

    map new_map = malloc(sizeof(graph_map));
    if (new_map == NULL) return NULL;

    new_map->n = n;
    new_map->matrix = malloc(n * sizeof *new_map->matrix);

    for (int i = 0; i < n; i++)
    {
        new_map->matrix[i] = calloc(new_map->n, sizeof(int));
    }
    
    return new_map;
}

/**
 * @brief Añade las aristas desde from a to en el grafo mapa
 * 
 * @param m mapa al que actualizar
 * @param from vertice donde comienza la arista
 * @param to vertice donde termina la arista
 * @return map devuelve el mapa actualizado
 */
map add_edges(map m, int from, int to)
{
    if(from < 0 || to < 0 || m == NULL || m->matrix == NULL || from >= m->n || to >= m->n) return NULL;

    m->matrix[from][to] = 1;
    m->matrix[to][from] = 1;

    return m;
}

/**
 * @brief Imprime el matriz de adyacencia del mapa
 * 
 * @param m 
 */
void print_map(map m)
{
    if (m == NULL || m->matrix == NULL) return;
    
    printf("\nMATRIZ DE ADYACENCIA DEL MAPA\n");
    printf("   ");

    for (int k = 0; k < m->n; k++)
    {
        printf("|%d", k);
    }
    
    printf("|");
    printf("\n");

    for (int i = 0; i < m->n; i++)
    {
        printf("|%d|", i);
        for (int j = 0; j < m->n; j++)
        {
            printf(" %d", m->matrix[i][j]);       
        }
        printf("\n");
    }
}
