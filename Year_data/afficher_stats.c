#include "projet.h"

void afficher_stats(int annee, const Info *info){
    int victimes = info->n1 + info->n2 + info->n3 + info->n4;
    
    annee = annee + 2005;
    printf("\n===== Statistiques de l'année %d =====\n\n", annee);
    printf("  Nombre d'accidents : %d\n", info->ntot);
    printf("  Nombre de victimes : %d\n\n", victimes);
    afficher_ligne("Indemnes", info->n1, victimes);
    afficher_ligne("Tues", info->n2, victimes);
    afficher_ligne("Blesses graves", info->n3, victimes);
    afficher_ligne("Blesses legers", info->n4, victimes);
}