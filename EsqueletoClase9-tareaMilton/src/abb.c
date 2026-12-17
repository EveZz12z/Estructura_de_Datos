/**
 * @file abb.c
 * @brief Funciones de árboles binarios de búsqueda (ABB) de productos
 *
 * Cada nodo del árbol guarda un producto y sus dos hijos. El orden lo da el
 * precio: en el subárbol izquierdo de un nodo están los productos más baratos
 * y en el derecho los más caros, por lo que no puede haber dos productos con
 * el mismo precio.
 *
 * Un árbol vacío es un puntero nulo. Por eso las funciones que pueden cambiar
 * la raíz (abb_insert, abb_delete_price y abb_delete_tree) retornan el árbol
 * resultante y se usan siempre de la forma ABB = abb_insert(P, ABB).
*/

#include "abb.h"

//==============================================================================
//        FUNCIONES DE INSERCIÓN
//==============================================================================

/**
 * @brief Inserta un producto en el ABB, según su precio
 *
 * Un producto más barato que el del nodo actual se inserta a la izquierda y
 * uno más caro a la derecha. El árbol pasa a ser el dueño de los strings del
 * producto, por lo que quien llama nunca debe liberarlo después de insertarlo.
 *
 * No se permiten precios repetidos: si ya existe un producto con ese precio se
 * imprime "Error" y se libera el producto entregado. Lo mismo ocurre si no hay
 * memoria para el nodo. Si el producto es inválido (name o provider en NULL,
 * es decir, un prod_create fallido) se imprime "Error" y el árbol queda
 * intacto.
 *
 * @param P Producto a insertar
 * @param T ABB donde se debe insertar el producto
 * @return SearchTree Referencia al ABB con el producto insertado
 */
SearchTree abb_insert(Product P, SearchTree T){
    // Un producto inválido viene de un prod_create fallido: no hay nada que
    // insertar. prod_delete es seguro porque free(NULL) no hace nada.
    if(P.name == NULL || P.provider == NULL){
        printf("Error: producto invalido\n");
        prod_delete(P);
        return T;
    }

    // Caso base: llegamos a un hueco, aquí va el nodo nuevo
    if(T == NULL){
        T = malloc(sizeof(struct Node));
        if(T == NULL){
            printf("Error: no hay memoria disponible\n");
            prod_delete(P);
            return NULL;
        }
        T->product = P;
        T->left = T->right = NULL;
        return T;
    }

    // Caso recursivo: bajamos por el lado que corresponda y el padre guarda
    // lo que retorna la llamada (así se "engancha" el nodo nuevo)
    if(P.price < T->product.price){
        T->left = abb_insert(P, T->left);
    }else if(P.price > T->product.price){
        T->right = abb_insert(P, T->right);
    }else{
        printf("Error: ya existe un producto con el precio %.2f\n", P.price);
        prod_delete(P);
    }
    return T;
}

//==============================================================================
//        FUNCIONES DE BÚSQUEDA
//==============================================================================

/**
 * @brief Busca en el ABB el producto que tiene un precio determinado
 *
 * En cada nodo se compara el precio buscado con el del nodo y se sigue por el
 * subárbol izquierdo (si es menor) o por el derecho (si es mayor), descartando
 * el otro. Se retorna el nodo que contiene el producto, no una copia.
 *
 * Si no existe un producto con ese precio, o el árbol está vacío, se imprime
 * un aviso con el precio buscado y se retorna un puntero nulo.
 *
 * @param price Precio del producto a buscar
 * @param T ABB donde se busca
 * @return Position Nodo que contiene el producto, o NULL si no se encuentra
 */
Position abb_find(float price, SearchTree T){
    if(T == NULL){
        printf("El arbol no tiene un producto de precio %.2f\n", price);
        return NULL;
    }
    if(price < abb_position_get_price(T)){
        return abb_find(price, T->left);
    }
    if(price > abb_position_get_price(T)){
        return abb_find(price, T->right);
    }
    return T;
}

/**
 * @brief Busca el producto más barato del ABB
 *
 * El más barato es siempre el nodo que queda más a la izquierda. Si el árbol
 * está vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T ABB donde se busca
 * @return Position Nodo con el producto más barato, o NULL si el árbol está vacío
 */
Position abb_find_min(SearchTree T){
    if(T == NULL){
        printf("Error: el arbol esta vacio\n");
        return NULL;
    }
    while(T->left != NULL){
        T = T->left;
    }
    return T;
}

/**
 * @brief Busca el producto más caro del ABB
 *
 * El más caro es siempre el nodo que queda más a la derecha. Si el árbol está
 * vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T ABB donde se busca
 * @return Position Nodo con el producto más caro, o NULL si el árbol está vacío
 */
Position abb_find_max(SearchTree T){
    if(T == NULL){
        printf("Error: el arbol esta vacio\n");
        return NULL;
    }
    while(T->right != NULL){
        T = T->right;
    }
    return T;
}

//==============================================================================
//        FUNCIONES DE RECORRIDO
//==============================================================================

/**
 * @brief Imprime el ABB en inorder (izquierda, raíz, derecha)
 *
 * Los productos salen ordenados de menor a mayor precio. Se imprime una línea
 * por producto, con el formato "nombre [precio]". Si el árbol está vacío no se
 * imprime nada.
 *
 * @param T ABB a imprimir
 */
void abb_print_inorder(SearchTree T){
    if(T == NULL){
        return;
    }
    abb_print_inorder(T->left);
    printf("%s [%.2f]\n", T->product.name, T->product.price);
    abb_print_inorder(T->right);
}

/**
 * @brief Imprime el ABB en preorder (raíz, izquierda, derecha)
 *
 * Se imprime una línea por producto, con el mismo formato que
 * abb_print_inorder: "nombre [precio]". Sirve para ver qué nodo es la raíz de
 * cada subárbol. Si el árbol está vacío no se imprime nada.
 *
 * @param T ABB a imprimir
 */
void abb_print_preorder(SearchTree T){
    if(T == NULL){
        return;
    }
    printf("%s [%.2f]\n", T->product.name, T->product.price);
    abb_print_preorder(T->left);
    abb_print_preorder(T->right);
}

/**
 * @brief Imprime el ABB en postorder (izquierda, derecha, raíz)
 *
 * Se imprime una línea por producto, con el mismo formato que
 * abb_print_inorder: "nombre [precio]". Cada nodo aparece después de sus dos
 * subárboles. Si el árbol está vacío no se imprime nada.
 *
 * @param T ABB a imprimir
 */
void abb_print_postorder(SearchTree T){
    if(T == NULL){
        return;
    }
    abb_print_postorder(T->left);
    abb_print_postorder(T->right);
    printf("%s [%.2f]\n", T->product.name, T->product.price);
}

//==============================================================================
//        FUNCIONES DE ELIMINACIÓN
//==============================================================================

/**
 * @brief Desengancha el nodo más barato de un ABB sin liberar su producto
 *
 * Función auxiliar de abb_delete_price (caso de dos hijos). El nodo más barato
 * no tiene hijo izquierdo, así que su lugar lo toma su hijo derecho (que puede
 * ser NULL). El producto NO se libera porque quien llama se lo queda.
 *
 * @param T ABB no vacío del que se desengancha el mínimo
 * @param min Salida: nodo desenganchado (su memoria la libera quien llama)
 * @return SearchTree ABB sin el nodo mínimo
 */
static SearchTree abb_detach_min(SearchTree T, Position* min){
    if(T->left == NULL){
        *min = T;
        return T->right;
    }
    T->left = abb_detach_min(T->left, min);
    return T;
}

/**
 * @brief Elimina del ABB el producto que tiene un precio determinado
 *
 * Se busca el nodo bajando por el árbol igual que en abb_insert, y el padre
 * guarda lo que retorna la llamada recursiva. Al encontrarlo hay tres casos:
 *  - Hoja: se libera y el padre pasa a apuntar a NULL.
 *  - Un solo hijo: se libera y el padre pasa a apuntar a ese hijo.
 *  - Dos hijos: el producto del nodo se reemplaza por el del sucesor (el más
 *    barato del subárbol derecho, que es el siguiente en orden) y ese nodo
 *    sucesor, que tiene a lo más un hijo, se desengancha. Así se mantiene la
 *    propiedad de ABB.
 *
 * Se libera la memoria del producto eliminado y la de su nodo. Si no existe un
 * producto con ese precio (o el árbol está vacío) se avisa por pantalla y el
 * árbol queda intacto.
 *
 * @param price Precio del producto a eliminar
 * @param T ABB del que se elimina
 * @return SearchTree ABB resultante (puede tener otra raíz o quedar vacío)
 */
SearchTree abb_delete_price(float price, SearchTree T){
    if(T == NULL){
        printf("Error: no hay un producto de precio %.2f para eliminar\n", price);
        return NULL;
    }

    if(price < T->product.price){
        T->left = abb_delete_price(price, T->left);
        return T;
    }
    if(price > T->product.price){
        T->right = abb_delete_price(price, T->right);
        return T;
    }

    // Encontrado: T es el nodo a eliminar
    if(T->left != NULL && T->right != NULL){
        // Dos hijos: el sucesor toma el producto de T
        Position succ = NULL;
        T->right = abb_detach_min(T->right, &succ);
        prod_delete(T->product);
        T->product = succ->product;
        free(succ); // solo el nodo: su producto ahora vive en T
        return T;
    }

    // Hoja o un solo hijo: el padre se queda con el hijo que exista (o NULL)
    Position child = (T->left != NULL) ? T->left : T->right;
    prod_delete(T->product);
    free(T);
    return child;
}

/**
 * @brief Elimina todos los nodos del ABB
 *
 * Se libera la memoria de todos los productos y nodos. Los nodos se liberan
 * en postorder (primero los dos subárboles y al final la raíz), porque si se
 * liberara la raíz primero se perdería el acceso a sus hijos. Después de
 * llamarla, T deja de ser válido, por lo que se debe asignar el valor
 * retornado: ABB = abb_delete_tree(ABB).
 *
 * @param T ABB a eliminar
 * @return SearchTree Siempre NULL (el árbol vacío)
 */
SearchTree abb_delete_tree(SearchTree T){
    if(T == NULL){
        return NULL;
    }
    abb_delete_tree(T->left);
    abb_delete_tree(T->right);
    prod_delete(T->product);
    free(T);
    return NULL;
}

//==============================================================================
//        FUNCIONES AUXILIARES
//==============================================================================

/**
 * @brief Devuelve el precio del producto que está en una posición del ABB
 *
 * Si la posición es nula se imprime "Error" y se retorna -1.
 *
 * @param P Posición (nodo) del ABB
 * @return float Precio del producto, o -1 si la posición es nula
 */
float abb_position_get_price(Position P){
    if(P == NULL){
        printf("Error: posicion nula\n");
        return -1;
    }
    return P->product.price;
}