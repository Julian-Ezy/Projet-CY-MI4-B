#include "projet.h"

void afficher_stats(int annee,Info *info){
    int victimestotal = info->n1 + info->n2 + info->n3 + info->n4;
    
    annee = annee + 2005; // car le année reçue est entre 0 et 19
    printf("\n===== Statistiques de l'année %d =====\n\n", annee);
    printf(" Nombre d'accidents : %d\n", info->ntot);
    printf(" Nombre de victimes : %d\n\n", victimestotal);
    afficher_ligne("Indemnes", info->n1, victimestotal);
    afficher_ligne("Tues", info->n2, victimestotal);
    afficher_ligne("Blesses graves", info->n3, victimestotal);
    afficher_ligne("Blesses legers", info->n4, victimestotal);
}