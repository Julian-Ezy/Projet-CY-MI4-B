#include "projet.h"

/* Demande les paramètres puis affiche la pyramide des âges correspondante */
void choix_age(const Age *tete, int inconnus){
    Parametre t;

    if(tete == NULL){
        printf("Aucune donnée d'âge exploitable dans ce fichier.\n");
        return;
    }

    t = parametre_menu();
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    afficher_ages(tete, &t, inconnus);
}