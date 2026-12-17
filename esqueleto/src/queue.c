/**
 * @file queue.c
 * @brief Funciones de colas de productos implementadas con arreglos circulares
*/
#include "queue.h"

static int succ(int value, Queue Q)
{

    if( value >= Q->capacity || value < 0 )
    {
            printf("Error con value excede los limites establecidos");
            return -1;
    }

    value++;

    if(value == Q->capacity)
    {
        return 0;
    }

    return value++;

}
Queue queue_create(int n)
{

    Queue Q= malloc(sizeof(struct QueueRecord));

    Q->array = malloc(n * sizeof(Product));
    Q->capacity = n;
    Q->size = 0;
    Q->front = 1;
    Q->rear = 0;
    return Q;

}
Queue queue_make_empty(Queue Q)
{



}
int queue_is_empty(Queue Q)
{

    if(Q->size == 0)
    {
        return 1;
    }
    return 0;

    /*
    Esto se puede hacer con ternarios

    condicion ? valor_verdadero:valor_si_es_falso

    int respuesta = (Q->size == 0) ? 1 : 0;

    return respuesta;

    o

    return (Q->size == 0) ? 1 : 0;
    */

}
int queue_is_full(Queue Q)
{

    return (Q->size == Q->capacity) ? 1 : 0;

}
Queue queue_enqueue(Product P, Queue Q)
{
    //Faltan comprobaciones
    Q->size++;
    Q->rear = suc(Q->rear, Q);
    Q->array[Q->rear] = P;
    return Q;

}
Product queue_dequeue(Queue Q)
{

    Q->front = suc(Q->front, Q);
    Q->size--;
    //(Proseguir con el return)

}
Product queue_front(Queue Q);
int queue_size(Queue Q)
{

    return Q->size;

}
void queue_print(Queue Q);
void queue_delete(Queue Q);
