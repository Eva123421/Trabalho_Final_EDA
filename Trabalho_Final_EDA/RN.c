#include<stdio.h>
#include<stdlib.h>

int T[]={45,30,60,20,35,50,70,25,55,80,15,40,65,75,10};

typedef enum{
    VERMELHO,
    PRETO
}Cor;

typedef struct NoRN{

    int valor;
    Cor cor;

    struct NoRN *pai;
    struct NoRN *esq;
    struct NoRN *dir;

}NoRN;

NoRN* criarNoRN(int valor){

    NoRN *novo = (NoRN*)malloc(sizeof(NoRN));

    novo->valor = valor;
    novo->cor = VERMELHO;

    novo->pai = NULL;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

void rotacaoEsquerda(NoRN **raiz, NoRN *x)
{
    NoRN *y = x->dir;

    x->dir = y->esq;

    if(y->esq != NULL)
        y->esq->pai = x;

    y->pai = x->pai;

    if(x->pai == NULL)
        *raiz = y;

    else if(x == x->pai->esq)
        x->pai->esq = y;

    else
        x->pai->dir = y;

    y->esq = x;
    x->pai = y;
}

void rotacaoDireita(NoRN **raiz, NoRN *y)
{
    NoRN *x = y->esq;

    y->esq = x->dir;

    if(x->dir != NULL)
        x->dir->pai = y;

    x->pai = y->pai;

    if(y->pai == NULL)
        *raiz = x;

    else if(y == y->pai->dir)
        y->pai->dir = x;

    else
        y->pai->esq = x;

    x->dir = y;
    y->pai = x;
}

void corrigirInsercao(NoRN **raiz, NoRN *z)
{
    while(z != *raiz &&
          z->pai != NULL &&
          z->pai->cor == VERMELHO)
    {
        NoRN *avo = z->pai->pai;

        if(z->pai == avo->esq)
        {
            NoRN *tio = avo->dir;

            if(tio != NULL &&
               tio->cor == VERMELHO)
            {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;

                z = avo;
            }
            else
            {
                if(z == z->pai->dir)
                {
                    z = z->pai;
                    rotacaoEsquerda(raiz, z);
                }

                z->pai->cor = PRETO;
                avo->cor = VERMELHO;

                rotacaoDireita(raiz, avo);
            }
        }
        else
        {
            NoRN *tio = avo->esq;

            if(tio != NULL &&
               tio->cor == VERMELHO)
            {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;

                z = avo;
            }
            else
            {
                if(z == z->pai->esq)
                {
                    z = z->pai;
                    rotacaoDireita(raiz, z);
                }

                z->pai->cor = PRETO;
                avo->cor = VERMELHO;

                rotacaoEsquerda(raiz, avo);
            }
        }
    }

    (*raiz)->cor = PRETO;
}

void imprimirRN(NoRN *raiz, int nivel)
{
    if(raiz == NULL)
    {
        for(int i = 0; i < nivel; i++)
            printf("   ");

        printf("NIL(P)\n");
        return;
    }

    imprimirRN(raiz->dir, nivel + 1);

    for(int i = 0; i < nivel; i++)
        printf("   ");

    if(raiz->cor == PRETO)
        printf("%d(P)\n", raiz->valor);
    else
        printf("%d(V)\n", raiz->valor);

    imprimirRN(raiz->esq, nivel + 1);
}

void inserirRN(NoRN **raiz, int valor)
{
    NoRN *z = criarNoRN(valor);

    NoRN *y = NULL;
    NoRN *pt = *raiz;

    while(pt != NULL)
    {
        y = pt;

        if(z->valor < pt->valor)
            pt = pt->esq;
        else
            pt = pt->dir;
    }

    z->pai = y;

    if(y == NULL)
    {
        *raiz = z;
    }
    else if(z->valor < y->valor)
    {
        y->esq = z;
    }
    else
    {
        y->dir = z;
    }

    z->esq = NULL;
    z->dir = NULL;
    z->cor = VERMELHO;

    corrigirInsercao(raiz, z);
}



int main(){

    // =========================
    // RUBRO-NEGRA
    // =========================

    NoRN *raizRN = NULL;

    for(int i = 0; i < 15; i++)
        inserirRN(&raizRN, T[i]);

    printf("\n\nRubro-Negra:\n");
    imprimirRN(raizRN, 0);

   
    return 0;
}