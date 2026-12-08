#include "projet.h"

void choix_age(const Age *tete, int noage){
    Parametre t;

    if(tete == NULL){
        printf("Aucune donnée d'âge exploitable dans ce fichier.\n");
        return;
    }

    t = parametre_menu();
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    afficher_ages(tete, &t, noage);
}