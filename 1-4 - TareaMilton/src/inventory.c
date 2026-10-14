/**
 * @file inventory.c
 * @brief Funciones relacionadas con inventarios de productos
*/
#include "inventory.h"


//==============================================================================
//        FUNCIONES RELACIONADAS CON LOS PRODUCTOS DEL INVENTARIO
//==============================================================================

/**
 * @brief Inserta un producto en el inventario, justo después de una posición
 *
 * El inventario pasa a ser el dueño de los strings del producto. Si la
 * inserción falla (producto inválido, es decir, con name o provider en NULL,
 * o falta de memoria) se imprime "Error", el inventario queda intacto y el
 * producto sigue siendo responsabilidad de quien llama. La posición puede ser
 * la cabecera.
 */
Inventory inv_insert(Product P, Inventory I, InventoryElement Position)
{
    
    if (I == NULL || Position == NULL || P.name == NULL || P.provider == NULL)
    {
        printf("Error\n");
        return I;
    }

    InventoryElement Aux = malloc(sizeof(struct Node));
    if (Aux == NULL)
    {
        printf("Error\n");
        return I;
    }

    Aux->product = P;
    Aux->next = Position->next;
    Aux->prev = Position;
    Position->next->prev = Aux;
    Position->next = Aux;
    return I;
}

Inventory inv_insert_first(Product P, Inventory I)
{

    //Evitamos en el caso que inventario sea NULL, el programa se caiga al intentar acceder a la cabecera del inventario
    if (I == NULL)
    {
        printf("Error\n");
        return I;
    }

    return inv_insert(P, I, inv_header(I));

}

Inventory inv_insert_last(Product P, Inventory I)
{

    //Evitamos en el caso que inventario sea NULL, el programa se caiga al intentar acceder a la cabecera del inventario
    if (I == NULL)
    {
        printf("Error\n");
        return I;
    }

    return inv_insert(P, I, inv_last(I));

}

Product* inv_retrieve(InventoryElement Position, Inventory I)
{

    if (I == NULL || Position == I || Position == NULL)
    {
        printf("Error\n");
        return NULL;
    }

    return &(Position->product);

}

Inventory inv_delete(InventoryElement Position, Inventory I)
{

    if (I == NULL || Position == I || Position == NULL)
    {
        printf("Error\n");
        return I;
    }
    Position->prev->next = Position->next;
    Position->next->prev = Position->prev;
    prod_delete(Position->product);
    free(Position);
    return I;


}

//==============================================================================
//        FUNCIONES RELACIONADAS CON LOS ÍNDICES DEL INVENTARIO
//==============================================================================
/**
 * @brief Devuelve la cabecera del inventario
 */
InventoryElement inv_header(Inventory I)
{
    return I;
}

/**
 * @brief Devuelve el primer elemento del inventario
 *
 * Si el inventario está vacío se retorna la cabecera.
 */
InventoryElement inv_first(Inventory I)
{
    return inv_forward(I);
}

/**
 * @brief Devuelve el último elemento del inventario
 *
 * Si el inventario está vacío se retorna la cabecera.
 */
InventoryElement inv_last(Inventory I)
{
    return inv_backward(I);
}

/**
 * @brief Devuelve el elemento siguiente del inventario
 */
InventoryElement inv_forward(InventoryElement Position)
{
    return Position->next;
}

/**
 * @brief Devuelve el elemento anterior del inventario
 */
InventoryElement inv_backward(InventoryElement Position)
{
    return Position->prev;
}
//==============================================================================
//        FUNCIONES RELACIONADAS CON LA TOTALIDAD DEL INVENTARIO
//==============================================================================

/**
 * @brief Crea un inventario vacío o vacía uno ya existente
 *
 * Si no hay memoria disponible se imprime "Error" y se retorna un puntero
 * nulo.
 *
 * @warning Si I no es NULL, el inventario se destruye (se libera I y todos sus
 * elementos) y se crea uno nuevo. Cualquier otra referencia al inventario
 * anterior queda inválida, por lo que se debe usar siempre el valor retornado.
 * Si I no está inicializado (ni es NULL ni apunta a un inventario válido) el
 * comportamiento es indefinido.
 */
Inventory inv_make_empty(Inventory I)
{
   if (I != NULL) //si I = NULL, no hay inventario que destruir
        inv_destroy(I);

    Inventory H = malloc(sizeof(struct Node)); //se crea la cabecera del inventario
    if (H == NULL)
    {
        printf("Error\n");
        return NULL;
    }
    H->product = (Product){NULL, 0, 0, NULL};
    H->next = H;
    H->prev = H;
    return H;

}

void inv_destroy(Inventory I)
{

    if (I == NULL)
        return;

    InventoryElement Current = I->next;   // ¿con qué nodo empiezas?
    while (Current != I)            // ¿cuándo debes parar?
    {
        InventoryElement Next = Current->next;  // guardar ANTES de liberar
        prod_delete(Current->product);             // libera name y provider
        free(Current);                    // libera el nodo
        Current = Next;
    }
    free(I);                        // libera la cabecera

}

void inv_print(Inventory I)
{

    if (I == NULL)
        return;

    if (inv_is_empty(I))
    {
        printf("Inventario vacio\n");
        return;
    }

    int count = 0;
    InventoryElement Current = inv_first(I);
    while (Current != I)
    {
        count++;
        Current = inv_forward(Current);
    }

    printf("Inventario (%d productos):\n", count);

    Current = inv_first(I);
    while (Current != I)
    {
        prod_print(Current->product);
        Current = inv_forward(Current);
    }

}

//==============================================================================
//        FUNCIONES DE COMPROBACIÓN DE ESTADO
//==============================================================================

int inv_is_last(InventoryElement Position, Inventory I)
{

    //Caso 1 = I == NULL
    //Caso 2 = Position es la cabecera
    if (I == NULL || Position == NULL)
    {
        return 0;
    }
    return Position != I && Position->next == I;

}

int inv_is_empty(Inventory I)
{

    if (I == NULL)
        return 1;
    return I->next == I;

}


//==============================================================================
//        FUNCIONES DE BUSQUEDA
//==============================================================================

Product* inv_find_by_name(char* name, Inventory I)
{

  if (I == NULL || name == NULL || inv_is_empty(I))
    {
        printf("Producto '%s' no encontrado\n", name ? name : "(null)");
        return NULL;
    }

    InventoryElement Front = inv_first(I);
    InventoryElement Back  = inv_last(I);
    int iter = 1;

    while (Front != Back && Front->prev != Back)   // mientras no se hayan encontrado ni cruzado
    {
        if (strcmp(Front->product.name, name) == 0)
        {
            printf("Producto '%s' encontrado en %d iteracion(es) por el puntero de avance\n", name, iter);
            return &(Front->product);
        }
        if (strcmp(Back->product.name, name) == 0)
        {
            printf("Producto '%s' encontrado en %d iteracion(es) por el puntero de retroceso\n", name, iter);
            return &(Back->product);
        }

        Front = inv_forward(Front);
        Back  = inv_backward(Back);
        iter++;
    }

    // Si los punteros se encontraron en el elemento central, falta compararlo
    if (Front == Back)
    {
        if (strcmp(Front->product.name, name) == 0)
        {
            printf("Producto '%s' encontrado en %d iteracion(es) por ambos punteros\n", name, iter);
            return &(Front->product);
        }
    }

    printf("Producto '%s' no encontrado\n", name);
    return NULL;

}
