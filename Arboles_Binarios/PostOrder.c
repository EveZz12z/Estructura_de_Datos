#include<stdio.h>

typedef int ElementType;
typedef struct Node* PtrToNode;
typedef PtrToNode Tree;
typedef PtrToNode Position;

struct Nodo
{
    ElementType Element;
    Position Left;
    Position Right;
    Tree *T;
};


void PostOrder(Tree T)
{
    if(T)
    {
        PostOrder(T->Left);
        PostOrder(T->Right);

        printf("%d ",T->Element);
    }
}

void PreOrder(Tree T)
{

    if(T)
    {
        printf("%d ",T->Element);
        PreOrder(T->Left);
        PreOrder(T->Right);
    }
}

int main()
{


}