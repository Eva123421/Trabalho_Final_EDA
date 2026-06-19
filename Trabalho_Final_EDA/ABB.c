#include<stdio.h>
#include<stdlib.h>

int T[]={45,30,60,20,35,50,70,25,55,80,15,40,65,75,10};

//struct do Nos
typedef struct NoABB{
    int valor;
    struct NoABB *esq;
    struct NoABB *dir;
}NoABB;

//Criar NoABB
NoABB* criarNoABB(int valor){
    NoABB *novo = (NoABB*)malloc(sizeof(NoABB));

    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

//InserirABB
NoABB* inserirABB(NoABB *raiz, int valor){

    if(raiz == NULL)
        return criarNoABB(valor);

    if(valor < raiz->valor)
        raiz->esq = inserirABB(raiz->esq, valor);

    else
        raiz->dir = inserirABB(raiz->dir, valor);

    return raiz;
}

//PreOrdem
void preOrdem(NoABB *raiz){

    if(raiz != NULL){
        printf("%d ", raiz->valor);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
    }
}

//EmOrdem
void emOrdem(NoABB *raiz){

    if(raiz != NULL){
        emOrdem(raiz->esq);
        printf("%d ", raiz->valor);
        emOrdem(raiz->dir);
    }
}

//PosOrdem
void posOrdem(NoABB *raiz){

    if(raiz != NULL){
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%d ", raiz->valor);
    }
}

//Altura
int altura(NoABB *raiz){

    if(raiz == NULL)
        return -1;

    int hEsq = altura(raiz->esq);
    int hDir = altura(raiz->dir);

    return (hEsq > hDir ? hEsq : hDir) + 1;
}

//ImrimirABB
void imprimirABB(NoABB *raiz, int nivel){

    if(raiz == NULL)
        return;

    imprimirABB(raiz->dir, nivel + 1);

    for(int i = 0; i < nivel; i++)
        printf("   ");

    printf("%d\n", raiz->valor);

    imprimirABB(raiz->esq, nivel + 1);
}



int main(){

    NoABB *raizABB = NULL;

    for(int i = 0; i < 15; i++)
        raizABB = inserirABB(raizABB, T[i]);

    printf("ABB:\n");
    imprimirABB(raizABB, 0);

    printf("\nPre-Ordem:\n");
    preOrdem(raizABB);

    printf("\n\nEm-Ordem:\n");
    emOrdem(raizABB);

    printf("\n\nPos-Ordem:\n");
    posOrdem(raizABB);

    printf("\n\nAltura: %d\n", altura(raizABB));

    return 0;
}
