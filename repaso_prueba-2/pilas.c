#include<stdio.h>

typedef int Save;
typedef struct Nodo* Puntero;
typedef Puntero Stack;

struct Nodo
{

    Save Producto;
    Puntero Next;

};

Stack Push(Save X, Stack S) //Insertar un elemento a la pila
{

    Puntero TmpCell;

    TmpCell = malloc(sizeof(struct Nodo));

    if(TmpCell == NULL)
    {
        FatalError ("Error en la memoria");
    }

    TmpCell -> Producto = X;     //Nuestro nuevo elemento/producto pasara a tener el valor de X
    TmpCell -> Next = S -> Next; //Nuestro nuevo elemento pasara a apuntar al que era el Next del centinela (S)
    S->Next = TmpCell;           //El centinela pasara a apuntar nuestro nuevo elemento

    return S;
}

Stack Pop(Stack S) //Para eliminar un elemento de la Pila
{

    Puntero FirstCell;  //Primer producto
    if(IsEmpty(S)) //Nos preguntamos si la pila esta vacia
    {
        Error("Empty Stack");
    }

    FirstCell = S ->Next; //Decimos que el producto/celda es el next del centinela
    S-> Next = S ->Next -> Next; //El centinela pasara a v er al siguiente dato que estaba abajo del que queremos eliminar
    free(FirstCell); //Liberamos memoria

    return S;
}

Save Top(Stack S) //Obtenemos el top
{

    if(!isEmpty(S))
    {
        return S->Next->Producto;
    }

    error("Pila esta vacia");
    return 0;
}