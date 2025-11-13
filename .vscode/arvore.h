#include <stdio.h>
#include <stdlib.h>
#ifndef ARVORE_H
#define ARVORE_H

typedef struct no_arvore {
    int chave;
    struct no_arvore *esq;
    struct no_arvore *dir;
} NoArvore;

typedef struct {
    NoArvore *raiz;
} Arvore;


Arvore* criar_arvore();


int inserir_arvore(Arvore *arv, int chave);


NoArvore* buscar_arvore(Arvore *arv, int chave);


int remover_arvore(Arvore *arv, int chave);


void percorrer_pre_ordem(NoArvore *no);
void percorrer_in_ordem(NoArvore *no);
void percorrer_pos_ordem(NoArvore *no);

void destruir_arvore(Arvore *arv);

#endif


Arvore* criar_arvore() {
    Arvore *arv = (Arvore*) malloc(sizeof(Arvore));
    if (arv != NULL) arv->raiz = NULL;
    return arv;
}


NoArvore* criar_no(int chave) {
    NoArvore *novo = (NoArvore*) malloc(sizeof(NoArvore));
    if (novo != NULL) {
        novo->chave = chave;
        novo->esq = novo->dir = NULL;
    }
    return novo;
}

NoArvore* inserir_rec(NoArvore *no, int chave) {
    if (no == NULL) return criar_no(chave);

    if (chave < no->chave)
        no->esq = inserir_rec(no->esq, chave);
    else if (chave > no->chave)
        no->dir = inserir_rec(no->dir, chave);
    
    return no;
}

int inserir_arvore(Arvore *arv, int chave) {
    if (arv == NULL) return 0;
    arv->raiz = inserir_rec(arv->raiz, chave);
    return 1;
}

/
NoArvore* buscar_arvore(Arvore *arv, int chave) {
    NoArvore *atual = arv->raiz;
    while (atual != NULL) {
        if (chave == atual->chave)
            return atual;
        else if (chave < atual->chave)
            atual = atual->esq;
        else
            atual = atual->dir;
    }
    return NULL;
}


NoArvore* encontrar_minimo(NoArvore *no) {
    while (no->esq != NULL)
        no = no->esq;
    return no;
}

NoArvore* remover_rec(NoArvore *no, int chave) {
    if (no == NULL) return NULL;

    if (chave < no->chave)
        no->esq = remover_rec(no->esq, chave);
    else if (chave > no->chave)
        no->dir = remover_rec(no->dir, chave);
    else {
        
        if (no->esq == NULL && no->dir == NULL) {
            
            free(no);
            return NULL;
        }
        else if (no->esq == NULL) {
           
            NoArvore *temp = no->dir;
            free(no);
            return temp;
        }
        else if (no->dir == NULL) {
            
            NoArvore *temp = no->esq;
            free(no);
            return temp;
        } else {
            
            NoArvore *sucessor = encontrar_minimo(no->dir);
            no->chave = sucessor->chave;
            no->dir = remover_rec(no->dir, sucessor->chave);
        }
    }
    return no;
}

int remover_arvore(Arvore *arv, int chave) {
    if (arv == NULL || arv->raiz == NULL) return 0;
    arv->raiz = remover_rec(arv->raiz, chave);
    return 1;
}


void percorrer_pre_ordem(NoArvore *no) {
    if (no != NULL) {
        printf("%d ", no->chave);
        percorrer_pre_ordem(no->esq);
        percorrer_pre_ordem(no->dir);
    }
}

void percorrer_in_ordem(NoArvore *no) {
    if (no != NULL) {
        percorrer_in_ordem(no->esq);
        printf("%d ", no->chave);
        percorrer_in_ordem(no->dir);
    }
}

void percorrer_pos_ordem(NoArvore *no) {
    if (no != NULL) {
        percorrer_pos_ordem(no->esq);
        percorrer_pos_ordem(no->dir);
        printf("%d ", no->chave);
    }
}


void destruir_nos(NoArvore *no) {
    if (no != NULL) {
        destruir_nos(no->esq);
        destruir_nos(no->dir);
        free(no);
    }
}

void destruir_arvore(Arvore *arv) {
    if (arv != NULL) {
        destruir_nos(arv->raiz);
        free(arv);
    }
}