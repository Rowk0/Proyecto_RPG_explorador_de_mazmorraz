#include "queue.h"

/**
 * @brief Crea una cola vacia e inicializada
 * 
 * @param n capacidad de elementos deseada en la cola
 * @return queue devuelve una cola creada
 */
queue queue_create(int n)
{
    queue new_queue = malloc(sizeof(struct queue_record));

    new_queue->arr = malloc(n * sizeof(int));

    new_queue->capacity = n;
    new_queue->rear = 0;
    new_queue->front = 1;
    new_queue->size = 0;

    return new_queue;
}