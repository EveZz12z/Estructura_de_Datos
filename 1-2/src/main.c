#include <stdio.h>
#include <string.h>
#include "producto.h"

/* COLORES ANSI */
// Estas cadenas se pueden colocar en medio de cadenas de caracteres para cambiar el color por terminal
#define RESET "\x1b[0m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"

/*
Cosas por ver en casita
1.-Crear un arreglo de productoos
2.-Inicializar el producto vacio
3.-Imprimir
4.-Funcion que inserte un producto en la posicion K
*/

int main(){
	printf(BLUE"================================================================================\n");
	printf("  Programa para gestionar productos\n");
	printf("================================================================================\n"RESET);

	// Creamos productos
	printf(MAGENTA"Creando productos...\n"RESET);

	Producto a = crear_producto("Producto A", 10.0, 10, "Proveedor A");
	Producto b = crear_producto("Producto B", 20.0, 20, "Proveedor B");
	Producto c = crear_producto("Producto C", 30.0, 30, "Proveedor C");
	Producto d = crear_producto("Producto D", 40.0, 40, "Proveedor D");

	// Imprimimos productos
	printf(MAGENTA"Imprimiendo productos...\n"RESET);
	imprimir_producto(a);
	printf("\n");
	imprimir_producto(b);
	printf("\n");
	imprimir_producto(c);
	printf("\n");
	imprimir_producto(d);

	// Eliminamos productos
	printf(MAGENTA"Eliminando productos...\n"RESET);
	eliminar_producto(a);
	eliminar_producto(b);
	eliminar_producto(c);
	eliminar_producto(d);

	return 0;
}