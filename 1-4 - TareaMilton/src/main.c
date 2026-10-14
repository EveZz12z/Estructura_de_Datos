#include <stdio.h>
#include <string.h>
#include "inventory.h"
#include "product.h"

int main()
{

  

	Inventory v = inv_make_empty(NULL);
	inv_find_by_name("Arroz", v);                       // vacío: no encontrado

	inv_insert_last(prod_create("A", 1, 1, "P"), v);
	inv_find_by_name("A", v);                           // 1 iteración, ambos
	inv_find_by_name("Z", v);                           // no encontrado

	inv_insert_last(prod_create("B", 1, 1, "P"), v);    // par: A B
	inv_find_by_name("A", v);                           // 1, avance
	inv_find_by_name("B", v);                           // 1, retroceso

	inv_insert_last(prod_create("C", 1, 1, "P"), v);    // impar: A B C
	inv_find_by_name("C", v);                           // 1, retroceso
	inv_find_by_name("B", v);                           // 2, ambos (central)
	inv_find_by_name("Z", v);                           // no encontrado

	inv_insert_last(prod_create("D", 1, 1, "P"), v);    // par: A B C D
	inv_find_by_name("C", v);                           // 2, retroceso
	inv_find_by_name("B", v);                           // 2, avance

	// inv_retrieve
	Product* p = inv_retrieve(inv_first(v), v);          // válido
	if (p != NULL) prod_print(*p);
	inv_retrieve(inv_header(v), v);                      // "Error"

	// inv_is_empty / inv_is_last
	printf("vacio: %d\n", inv_is_empty(v));              // 0
	printf("ultimo: %d\n", inv_is_last(inv_last(v), v)); // 1
	printf("cabecera ultimo: %d\n", inv_is_last(inv_header(v), v)); // 0
	printf("NULL vacio: %d\n", inv_is_empty(NULL));      // 1

	// insert con producto inválido
	Product malo = {NULL, 1, 1, NULL};
	inv_insert_last(malo, v);                            // "Error"

	// insert en inventario NULL (el producto es nuestra responsabilidad)
	Product ok = prod_create("X", 1, 1, "P");
	inv_insert_last(ok, NULL);                           // "Error"
	prod_delete(ok);

	// delete y print
	inv_delete(inv_last(v), v);
	inv_print(v);

	// make_empty sobre inventario con datos
	v = inv_make_empty(v);
	inv_print(v);                                        // vacío

	inv_destroy(v);
	return 0;

}
