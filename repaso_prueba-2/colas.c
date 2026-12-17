#include<stdio.h>

#define MinQueueSize 5
typedef int Save;

struct QueueRecord
{
    int Capacidad; //Capacidad maxima
    int Front;
    int Rear;
    int Size; //Tamaño
    Save *Array;
};

typedef struct QueueRecord* Queue;

static int Succ(int Value, Queue Q) //Succ calcula la posición siguiente en un arreglo circular
{
    if (++Value == Q->Capacidad) //Sumamos 1 a value y lo comparamos con el nuevo valor de la capacidad
        Value = 0;               //Si luego de sumarle 1 a value es igual a la capacidad quiere decir que salimos del arreglo asi que lo devolvemos a la posicion 0
    return Value;
}

Queue CreateQueue(int MaxElements) //Para crear cola
{

    Queue Q; //Puntero
    if(MaxElements < MinQueueSize) //Si se pide una cola mas pequeña que el num permitido
    {
        Error("Queue size is too small");
        return NULL;
    }

    //Reservamos espacio en memoria
    Q = malloc(sizeof(struct QueueRecord));

    if(Q == NULL) //    Si malloc falla el progrma termina
    {
        FatalError("Out of space!!");    
    }

    //Creamos un arreglo de datos 
    Q->Array = malloc(sizeof(Save) * MaxElements);  //Se reserva un bloque para MaxElements
    if(Q->Array == NULL)
    {
        FatalError("Out of space !!!");
    }
    //Se anotan cuantos elementos caben como maximo
    Q->Capacidad = MaxElements;
    
    //Dejamos la cola vacia
    MakeEmpty(Q);
    //Devolvemos el puntero a la cola ya armada
    return Q;
}

Queue Enqueue (Save X, Queue Q)
{

    if(IsFull(Q)) //Verificamos que haya espacio
    {
        Error("Cola ya se encuentra llena");
    }
    else
    {
        Q->Size++; //Aumentamos el tamaño
        Q->Rear = Succ(Q->Rear,Q); //Movemos el rear de lugar
        Q->Array[Q->Rear] = X; //Guardamos el dato, X en la nueva posicon de Rear
    }
    //Devolvemos la cola ya actulizada
    return Q;
}

Queue Dequeue(Queue Q)
{
    
    if(IsEmpty(Q)) //Nos fijamos si hay algo dentro de la cola
    {
        Error("Empty queue");
    }
    else
    {
        Q->Size--; //Restamos el tamaño
        Q->Front = Succ(Q->Front, Q); //Movemos el front de lugar
    }
    return Q;

}

