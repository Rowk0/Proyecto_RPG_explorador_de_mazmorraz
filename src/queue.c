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

/**
 * @brief Introduce un elemento int a la cola
 * 
 * @param x Entero a introducir
 * @param q Cola en el que introducirl el entero
 * @return queue Devuelve la cola actualizada
 */
queue queue_enqueue(int x, queue q)
{
    if (q->size == q->capacity)
    {
        printf("\nError: queue_enqueue cola llena\n");
        return q;
    }
    
    q->size++;
    q->rear++;

    if (q->rear == q->capacity)
    {
        q->rear = 0;
    }

    q->arr[q->rear] = x;

    return q;
}

/**
 * @brief Elimina y devuelve el primer elemento de la cola
 * 
 * @param q Cola a la que eliminar su front
 * @return int Entero a devolver
 */
int queue_dequeue(queue q)
{
    if (q->size == 0)
    {
        printf("\nError: queue_dequeue cola vacia\n");
        return -1;
    }
    
    int x = q->arr[q->front];
    q->size--;
    q->front++;
    
    if (q->front == q->capacity)
    {
        q->front = 0;
    }

    return x;
}

/**
 * @brief Libera el espacio pedido por la cola
 * 
 * @param q Cola a liberar
 */
void queue_free(queue q)
{
    if (q == NULL)
    {
        printf("\nError: queue_free parametro nulo\n");
        return;
    }

    free(q->arr);
    free(q);
}

/**
 * @brief Imprime la cola
 * 
 * @param q Cola a imprimir
 */
void queue_print(queue q)
{
    if (q->size == 0)
    {
        printf("\nCola vacia 0/%d: front: %d, rear: %d\n", q->size, q->front, q->rear);
        return;
    }
    
    printf("Cola %d/%d: front: %d, rear: %d (", q->size, q->capacity, q->front, q->rear);

    int i = q->front;
    for (int j = 0; j < q->size; j++)
    {
        printf(" %d ", q->arr[i]);
        i++;

        if (i == q->capacity)
        {
            i = 0;
        }
    }

    printf(")");
    printf("\n");
}