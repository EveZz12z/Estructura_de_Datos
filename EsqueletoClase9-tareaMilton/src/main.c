/**
 * @file main.c
 * @brief Programa de prueba del ABB de productos
 */
#include <stdio.h>
#include <string.h>
#include "abb.h"
#include "product.h"

/* COLORES ANSI (para q todo te bonito :D) */
#define RESET "\x1b[0m"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"

/**
 * @brief Construye el ABB de ejemplo de la clase
 *
 *            1500 Pan
 *           /          \
 *     800 Leche         2500 Queso
 *     /      \          /        \
 * 400 Sal  1000 Te  2000 Cafe  3000 Vino
 *
 * @return SearchTree ABB con los 7 productos
 */
static SearchTree build_tree(void){
	SearchTree T = NULL;
	T = abb_insert(prod_create("Pan",   1500, 20, "Panaderia Sur"), T);
	T = abb_insert(prod_create("Leche",  800, 15, "Lacteos Patagonia"), T);
	T = abb_insert(prod_create("Queso", 2500,  8, "Lacteos Patagonia"), T);
	T = abb_insert(prod_create("Sal",    400, 50, "Salinas del Sur"), T);
	T = abb_insert(prod_create("Te",    1000, 30, "Hierbas Australes"), T);
	T = abb_insert(prod_create("Cafe",  2000, 12, "Tostaduria Austral"), T);
	T = abb_insert(prod_create("Vino",  3000,  6, "Vinos del Maule"), T);
	return T;
}

/**
 * @brief Muestra el arbol en preorder (estructura) e inorder (orden)
 *
 * @param T ABB a mostrar
 */
static void show_tree(SearchTree T){
	printf(YELLOW "  preorder:" RESET "\n");
	abb_print_preorder(T);
	printf(YELLOW "  inorder:" RESET "\n");
	abb_print_inorder(T);
}

/**
 * @brief Elimina un precio y muestra como queda el mismo arbol
 *
 * @param price Precio a eliminar
 * @param T ABB del que se elimina
 * @return SearchTree ABB resultante
 */
static SearchTree delete_and_show(float price, SearchTree T){
	printf(GREEN "-> abb_delete_price(%.0f)" RESET "\n", price);
	T = abb_delete_price(price, T);
	show_tree(T);
	return T;
}

/**
 * @brief Prueba todas las funciones del ABB, incluidos los casos de error
 *
 * @return int 0 al terminar
 */
int main(){
	SearchTree ABB = NULL;
	Position p;

	printf(MAGENTA "================================================================================\n");
	printf("  Programa para probar ABB de productos (la clave es el precio)\n");
	printf("================================================================================" RESET "\n");

	// ------------------------------------------------------------------
	printf(BLUE "\n======ARBOL VACIO======" RESET "\n");
	abb_print_inorder(ABB);  // No imprime nada
	p = abb_find(1500, ABB); // Avisa que no lo encontro
	p = abb_find_min(ABB);   // Error, arbol vacio
	p = abb_find_max(ABB);   // Error, arbol vacio

	// ------------------------------------------------------------------
	printf(BLUE "\n======INSERTANDO PRODUCTOS======" RESET "\n");
	/*
	 *            1500 Pan
	 *           /          \
	 *     800 Leche         2500 Queso
	 *     /      \          /        \
	 * 400 Sal  1000 Te  2000 Cafe  3000 Vino
	 */
	ABB = abb_insert(prod_create("Pan",   1500, 20, "Panaderia Sur"), ABB);
	ABB = abb_insert(prod_create("Leche",  800, 15, "Lacteos Patagonia"), ABB);
	ABB = abb_insert(prod_create("Queso", 2500,  8, "Lacteos Patagonia"), ABB);
	ABB = abb_insert(prod_create("Sal",    400, 50, "Salinas del Sur"), ABB);
	ABB = abb_insert(prod_create("Te",    1000, 30, "Hierbas Australes"), ABB);
	ABB = abb_insert(prod_create("Cafe",  2000, 12, "Tostaduria Austral"), ABB);
	ABB = abb_insert(prod_create("Vino",  3000,  6, "Vinos del Maule"), ABB);

	printf(BLUE "\n======INSERTANDO UN PRECIO REPETIDO======" RESET "\n");
	ABB = abb_insert(prod_create("Galletas", 1500, 40, "Panaderia Sur"), ABB); // Debe fallar

	// ------------------------------------------------------------------
	printf(BLUE "\n======IMPRIMIENDO EN INORDER (de menor a mayor precio)======" RESET "\n");
	abb_print_inorder(ABB);

	// ------------------------------------------------------------------
	printf(BLUE "\n======BUSQUEDAS======" RESET "\n");
	p = abb_find(1000, ABB);
	if(p != NULL){
		printf(GREEN "Encontrado: " RESET);
		prod_print(p->product);
	}
	p = abb_find(1234, ABB); // No existe: avisa
	if(p == NULL){
		printf(GREEN "OK: " RESET "abb_find retornó NULL\n");
	}

	p = abb_find_min(ABB);
	printf(GREEN "Más barato: " RESET "%s\n", p->product.name);
	p = abb_find_max(ABB);
	printf(GREEN "Más caro:   " RESET "%s\n", p->product.name);

	// ------------------------------------------------------------------
	printf(BLUE "\n======RECORRIDOS PREORDER Y POSTORDER======" RESET "\n");
	printf(YELLOW "preorder (raiz, izq, der):" RESET "\n");
	abb_print_preorder(ABB);
	printf(YELLOW "postorder (izq, der, raiz):" RESET "\n");
	abb_print_postorder(ABB);

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINAR: ARBOL VACIO Y PRECIO QUE NO EXISTE======" RESET "\n");
	SearchTree vacio = NULL;
	vacio = abb_delete_price(100, vacio); // Avisa, sigue vacio
	if(vacio == NULL){
		printf(GREEN "OK: " RESET "el arbol vacio sigue vacio\n");
	}
	ABB = delete_and_show(1234, ABB);      // Avisa, arbol intacto

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINAR UNA HOJA (400 Sal)======" RESET "\n");
	ABB = delete_and_show(400, ABB);

	printf(BLUE "\n======ELIMINAR NODO CON SOLO HIJO DERECHO (800 Leche, solo le queda Te)======" RESET "\n");
	ABB = delete_and_show(800, ABB);

	printf(BLUE "\n======ELIMINAR NODO CON DOS HIJOS QUE NO ES LA RAIZ (2500 Queso)======" RESET "\n");
	ABB = delete_and_show(2500, ABB);
	ABB = abb_delete_tree(ABB);

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINAR NODO CON SOLO HIJO IZQUIERDO (800 Leche sin Te)======" RESET "\n");
	ABB = build_tree();
	ABB = delete_and_show(1000, ABB); // Leche queda solo con Sal
	ABB = delete_and_show(800, ABB);  // Leche tiene solo hijo izquierdo
	ABB = abb_delete_tree(ABB);

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINAR LA RAIZ CON DOS HIJOS (1500 Pan)======" RESET "\n");
	ABB = build_tree();
	ABB = delete_and_show(1500, ABB); // El sucesor (2000 Cafe) pasa a ser la raiz
	ABB = abb_delete_tree(ABB);

	printf(BLUE "\n======ELIMINAR LA RAIZ CON UN SOLO HIJO======" RESET "\n");
	ABB = abb_insert(prod_create("Pan",   1500, 20, "Panaderia Sur"), ABB);
	ABB = abb_insert(prod_create("Leche",  800, 15, "Lacteos Patagonia"), ABB);
	ABB = delete_and_show(1500, ABB); // Leche pasa a ser la raiz
	ABB = abb_insert(prod_create("Queso", 2500,  8, "Lacteos Patagonia"), ABB);
	ABB = delete_and_show(800, ABB);  // Raiz con solo hijo derecho: Queso

	printf(BLUE "\n======ELIMINAR LA RAIZ QUE ES HOJA (arbol de un solo nodo)======" RESET "\n");
	ABB = delete_and_show(2500, ABB); // El arbol queda vacio
	if(ABB == NULL){
		printf(GREEN "OK: " RESET "el arbol quedo vacio\n");
	}

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINAR TODOS LOS PRODUCTOS UNO A UNO======" RESET "\n");
	ABB = build_tree();
	float precios[] = {1500, 400, 3000, 2000, 800, 2500, 1000};
	for(size_t i = 0; i < sizeof(precios) / sizeof(precios[0]); i++){
		ABB = abb_delete_price(precios[i], ABB);
	}
	if(ABB == NULL){
		printf(GREEN "OK: " RESET "se eliminaron los 7 productos y el arbol quedo vacio\n");
	}

	// ------------------------------------------------------------------
	printf(BLUE "\n======ELIMINANDO TODO EL ARBOL======" RESET "\n");
	ABB = build_tree();
	ABB = abb_delete_tree(ABB);
	if(ABB == NULL){
		printf(GREEN "OK: " RESET "abb_delete_tree retornó NULL\n");
	}

	return 0;
}