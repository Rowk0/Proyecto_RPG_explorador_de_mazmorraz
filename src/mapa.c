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

    map new_map = malloc(sizeof(struct graph_map));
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
 * Solo referenciando a los ids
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
 * @param m mapa al que imprimir
 */
void print_map(map m)
{
    if (m == NULL || m->matrix == NULL) return;
    
    printf("\nMATRIZ DE ADYACENCIA DEL MAPA\n");
    printf("   ");

    //pimera fila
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

/**
 * @brief Convertidor de ids a indices de la matriz del mapa
 * 
 * @param m mapa
 * @param hab arreglo de habitaciones
 * @param index indice del id que se quiere conocer
 * @return int devuelve el id
 */
int index_to_id(map m, habitacion hab[], int index)
{
    return hab[index].id;
}

/**
 * @brief Se desconecta las conexiones pertenecientes al nodo del indice
 * 
 * @param m mapa al que actualizar
 * @param index indice del nodo al que borrar
 * @return map devuelve el mapa actualizado
 */
map remove_hab(map m, int index)
{
    if (m == NULL || index < 0 || index >= m->n) 
    {
        printf("\nError: funcion remove_hab\n");
        return m;
    }

    for (int i = 0; i < m->n; i++)
    {
        m->matrix[index][i] = -1;
        m->matrix[i][index] = -1;
    }

    return m;
}