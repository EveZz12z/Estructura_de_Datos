#include<stdio.h>
#include<string.h>

#define MAX 5

struct _stack{
    int *arr;
}Product;

void make_empty(int k){
    Product.arr = malloc(sizeof(int)*k);
}

void push(int k, int p, int x){
    if(p<k){
        Product.arr[p] = x;
        p++;
    }
    return;
}

void pop(int p){
    if(p>0){
        p--;
    }
    return Product.arr[p];

}

int main(){

    make_empty(MAX);
    /*tamaño*/ int k = MAX;
    /*Posicion*/ int p = 0;
    push(k, p, 10);
    p++;
    push(k, p, 20);
    p++;
    push(k, p, 30);
    p++;

    pop(p);
    p--;
    pop(p);
    p--;
   
    for(int i=0; i<p; i++){
        printf("El valor de Product.arr[%d] es: %d\n", i, Product.arr[i]);
    }
    
}
//intento de hacerlo con arreglos xd