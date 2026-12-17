#include<stdio.h>

typedef int Save;                   //Dato que guarda la informacion de los nodos
typedef struct Nodo* Puntero;       //Puntero que apuntara hacia los nodos
typedef Puntero Lista;               //El punto de inicio de nuestra estructura
typedef Puntero Posicion;           //Un punto de posicion especifico

struct Nodo
{

    Save Producto;
    Posicion Next;
    Posicion Prev;

};

Lista MakeEmpty(Lista L)
{

    if(!isEmpty(L))
    {
        deleteLista(L);
    }
    L = malloc(sizeof(struct Nodo));
    if(L == NULL)
    {
        FatalError("Out of memory !");
    }
    L->Prev = NULL;
    L->Next = NULL;

return L;
}

void PrintForward(Lista L) //Recorre la lista hacia adelante.
{

    Posicion P = First(L); //First(L) devuelve L->Next, o sea el primer nodo real

    while(P != NULL) //SI no hemos pasado el ultimo nodo (P no mira a NULL)
    {
        printf("%d\n", Retrieve(P));  //Se imprime el valor del nodo actual con Retrieve
        P= Forward(P); //Avanzamos hacia adelante con Fordward (P->Next)
    }
    /*
    Cuando llegamos al final P mira a null
    P->Next = NULL
    se termina el ciclo
    */
}

void PrintBackward(Lista L) //Recorre la lista hacia atras.
{

    Posicion P = L; //Partimos desde el Centinela

    //Avanzamos hasta que P->Next = NULL    
    while(P->Next != NULL)  //Nos quedamos parados en P->Next != NULL (EL primer producto desigual a null) 
    {
        P = P->Next;
    }
    while(P != L)
    {
        printf("%d\n", Retrieve(P));
        P=Backward(P);  //se retrocede con Backward(P) (que equivale a P->Prev)
    }
    //El ciclo se termina hasta que P vuelva al centinela

}

void Insertar(Save X, Lista L, Posicion P) //Insertar nodo en lista doblemente enlazada
{

    Posicion TmpCell;
    TmpCell= malloc(sizeof(struct Nodo));

    if(TmpCell == NULL)
    {
        FatalError("¡Error en memoria!");
    }

    TmpCell->Producto = X;
    TmpCell->Next = P->Next; //Pasamos a apuntar al puntero de adelante del que estaba apuntando P
    TmpCell->Prev = P;       //Apuntamos hacaia el Nodo de atras

    if(P->Next != NULL) //Si p es el ultimo nodo esto evita que intentemoa acceder a NULL ya q se caeria el programa
    {
        P->Next->Prev = TmpCell; //El siguiente Nodo de TmpCell apuntara hacia TmpCell (es decir hacia atras)
    }

    P->Next = TmpCell;//EL nodo anterior apunta hacia el nuevo
    return L;
}

Lista Eliminar(Save X, Lista L)
{

    Posicion P;
    P= Find(X, L);  // Buscamos en la lista el nodo que contenga el valor X
    
    if(P != NULL)
    {

        if(P->Next != NULL)
        {
            P->Next->Prev = P->Prev;    //El nodo adelante del que queremos eliminar pasara a apuntar al que estaba detras del q queremos eliminar
        }

        if(P->Prev != NULL)
        {
            P->Prev->Next = P->Next; //El nodo detras del que queremos elimar pasara apuntar al nodo de adelante
        }
       free(P);
    }
    return L;
}

/*
Header(L): Devuelve la posición del nodo centinela (L).
First(L): Devuelve el primer elemento real (L->Next).
Retrieve(P): Devuelve el elemento almacenado (P->Element)
Forward(P): Avanza una posición (P->Next).
Backward(P): Retrocede una posición (P->Prev).
*/

