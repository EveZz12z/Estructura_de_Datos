#include<stdio.h>
#include<stdlib.h>

typedef struct nodos{

    int e;
    struct nodos *siguiente;
}Nodos;

void insertarInicio(Nodos **cabeza, int valor){

    Nodos *nuevo = malloc(sizeof(Nodos));
    if (nuevo == NULL){ 
        printf("Error: No se pudo asignar memoria.\\n"); return;
    }
    nuevo->e = valor;
    nuevo->siguiente = *cabeza;
    *cabeza = nuevo;

}

void imprimirLista(Nodos *cabeza){

    Nodos *actual = cabeza;
    while (actual != NULL){
        printf("%d -> ", actual->e);
        actual = actual->siguiente;
    }
    printf("NULL\n");

}

int main(){

    


}

