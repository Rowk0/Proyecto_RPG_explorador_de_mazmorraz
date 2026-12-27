#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Cola de enteros de capacidad fija
 * 
 */
struct queue_record
{
    int *arr;
    int capacity;
    int rear;
    int front;
    int size;
};

typedef struct queue_record *queue;

//====================
//FUNCIONES DE LA COLA
//====================
queue queue_create(int n);
queue queue_enqueue(int x, queue q);
int queue_dequeue(queue q);
void queue_print(queue q);

#endif