#include "projet.h"

// Libère tous les chaînons de la liste 
void liberer_age(Age *tete){
    Age *suivant;

    while(tete != NULL){
        suivant = tete->suivant;    /* on garde le suivant avant de libérer */
        free(tete);
        tete = suivant;
    }
}