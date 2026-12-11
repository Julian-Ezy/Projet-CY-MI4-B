#include "projet.h"

void liberer_victimes(Victime *tete){
    Victime *p;

    while (tete != NULL) {
        p = tete;
        tete = tete->suivant;
        free(p);
    }
}

void liberer_vehicules(Vehicule *tete){
    Vehicule *p;

    while (tete != NULL){
        p = tete;
        tete = tete->suivant;

        liberer_victimes(p->Vi);

        free(p);
    }
}

void liberer_AVL(AVL *tete){
    if (tete == NULL){
        return;
    }

    liberer_AVL(tete->fg);

    liberer_AVL(tete->fd);

    liberer_vehicules(tete->Ve);

    free(tete);
}