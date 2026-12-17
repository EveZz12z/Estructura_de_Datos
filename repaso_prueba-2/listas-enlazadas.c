#include<stdio.h>

//Este dato guardara los nodos
typedef int Save;

//Puntero que apuntara de un nodo a otro
typedef struct Nodo* Puntero;

//El punto de inicio que representa la estructura
typedef Puntero  Lista;

//Un punto que representa la posicion de manera especifica
typedef Puntero Posicion;

struct Nodo
{
    Save Producto;
    int Producto;
    Puntero* Next;
};

Lista MakeEmpty(Lista L) //Inicamos la lista
{

    L = malloc(sizeof(struct Nodo));

    if(L == NULL)
    {
        FatalError("¡Error en la memoria!");
    }
    L->Next = NULL;

    return L;


    /*
    Para el main;

    List L;
    L = MakeEmpty (L);
    */
}

void PrintLista (Lista L)
{

    Posicion actual = L->Next;
    printf("\nLista actual: ");
    
    if(actual == NULL)
    {
        printf("Lista vacia");
    }
     while(actual != NULL)
     {
        printf("%d", actual->Producto);
        actual = actual->Next;
     }
     printf("\n");
}

void InsertarNodo(Save X, Lista L, Posicion P)
{

    Posicion TmpCell;

    TmpCell = malloc(sizeof(struct Nodo));
    if(TmpCell == NULL)
    {
        FatalError("Error en la memoria");
    }

    TmpCell->Producto = X; //Se mete el valor X dentro de la cajita nueva (Nodo)
    TmpCell->Next = P->Next; //Apuntamos al siguiente nodo (En el ejem d ela profe seria el 8)
    P->Next = TmpCell; //El  nodo anterio deja de  apuntar al anterior nodo y pasa a apuntar a X (en el ejem de la profe 17 pasa a mirar a X)
    //Cent-> 17-> 8-> NULL
    //Cenr-> 17-> X-> 8->NULL
}


Posicion Encontrar(Save X, Lista L)
{

    Posicion P;
    P = L->Next;

    while(P != NULL && P->Producto != X)
    {
        P= P->Next;
    }

    if(P == NULL)
    {
            printf("%d no esta en la lista\n\n", X);
    }
    else
    {
        printf("%d ¡encontrado! esta en %p\n\n", X, (void*)P);
    }

    return P;

}

void Eliminar(Save X, Lista L)
{

    Posicion Anterior, TmpCell;

    //Nodo justo antes del valor X, (Pq es lista simple enlazada)
    Anterior = EncontrarAnterior(X, L); //FindPrevious == EncontrarAnterior
    if(Anterior == NULL)
    {
        printf("%d No existe/ No esta", X); //En caso de que X no se encuentre (caso especial)
        return;
    }

    //Guardamos el nodo a eliminar en TmpCell (asi no se pierde)
    TmpCell = Anterior->Next;           //Guardamos el Nodo a borrar

    //Apuntamos al siguiente nodo del nodo que queremos eliminar (El nodo que guardamos en TmpCell)
    Anterior->Next = TmpCell->Next;

    free(TmpCell); //Liberamos la memoria sino habria una Memory Leak (Fuga de memoria)

}

