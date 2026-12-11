#include "projet.h"

AVL *creationArbre(char *id){
    AVL *a = malloc(sizeof(AVL));
    if(a == NULL){
        fprintf(stderr, "Erreur : allocation mémoire échouée.\n");
        exit(1);
    }
    strcpy(a->ida, id);
    a->eq = 0;
    a->fg = NULL;
    a->fd = NULL;
    a->Ve = NULL;
    return a;
}

AVL *insertionAVL(AVL *a, char *id, int *h){
    if (a == NULL){
        *h = 1;
        return creationArbre(id);
    }
    if (strcmp(id, a->ida) < 0){
        a->fg = insertionAVL(a->fg, id, h);
        *h = -(*h);
    }
    else if (strcmp(id, a->ida) > 0){
        a->fd = insertionAVL(a->fd, id, h);
    }
    else{
        *h = 0;
        return a;
    }
    if (*h != 0){
        a->eq = a->eq + *h;
        a = equilibrage(a);
        if (a->eq == 0){
            *h = 0;
        }
        else{
            *h = 1;
        }
    }
    return a;
}

int minimum(int a, int b){
    if (a < b){ 
        return a;
    }
    return b;
}


int maximum(int a, int b){
    if (a > b){
        return a;
    }
    return b;
}

AVL *rotationGauche(AVL *a){
    AVL *pivot = a->fd;
    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->eq = eq_a - maximum(eq_p, 0) - 1;
    pivot->eq = minimum(eq_a - 2,minimum(eq_a + eq_p - 2, eq_p - 1));
    return pivot;
}

AVL *rotationDroite(AVL *a){
    AVL *pivot = a->fg;
    int eq_a = a->eq;
    int eq_p = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->eq = eq_a - minimum(eq_p, 0) + 1;
    pivot->eq = maximum(eq_a + 2,maximum(eq_a + eq_p + 2, eq_p + 1));
    return pivot;
}

AVL *doubleRotationDroite(AVL *a){

    a->fg = rotationGauche(a->fg);
    a = rotationDroite(a);
    return a;
}

AVL *doubleRotationGauche(AVL *a){

    a->fd = rotationDroite(a->fd);
    a = rotationGauche(a);
    return a;
}

AVL *equilibrage(AVL *a){
    if (a == NULL){
        return NULL;
    }
    if (a->eq == 2){
         if (a->fd == NULL){
            return a;
        }
        if (a->fd->eq == -1){
            return doubleRotationGauche(a);
        }
        else{
            return rotationGauche(a);
        }
    }

    else if (a->eq == -2){
        if (a->fg == NULL){
            return a;
        }
        if (a->fg->eq == 1){
            return doubleRotationDroite(a);
        }
        else{
            return rotationDroite(a);
        }
    }
    return a;
}