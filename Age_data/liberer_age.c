#include "projet.h"

// Libère tous les chaînons de la liste 
void liberer_age(Age *tete){
    Age *suivant;

    while(tete != NULL){
        suivant = tete->suivant;    // on free 1 par 1 
        free(tete);
        tete = suivant;
    }
}