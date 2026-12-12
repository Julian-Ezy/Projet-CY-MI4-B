#include "projet.h"


void liberer_age(Age *tete){
    Age *p;

    while(tete != NULL){ // plutot clair on free en parcourant la liste jusqu'à qu'elle soit nul
        p = tete->suivant;    
        free(tete);
        tete = p;
    }
}