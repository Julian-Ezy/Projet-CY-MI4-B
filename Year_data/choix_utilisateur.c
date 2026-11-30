#include "projet.h"

/* Lit un entier au clavier. Retourne -1 si la saisie n'est pas un nombre.
   Si la saisie est fermée (Ctrl+D), on quitte le programme. */
int lire_entier(void){
    char texte[64];
    int n;

    if(fgets(texte, sizeof(texte), stdin) == NULL){
        printf("\nFin de la saisie. Au revoir !\n");
        exit(0);
    }
    if(sscanf(texte, "%d", &n) != 1){
        return -1;
    }
    return n;
}

/* Affiche un nombre de victimes et son pourcentage */
static void afficher_ligne(const char *nom, int valeur, int total){
    double pourcent = 0;

    if(total > 0){
        pourcent = 100.0 * valeur / total;
    }
    printf("  %-16s : %8d  (%5.2f %%)\n", nom, valeur, pourcent);
}

/* Affiche les statistiques d'une année */
static void afficher_stats(int annee, const Info *info){
    int victimes = info->n0 + info->n1 + info->n2 + info->n3 + info->n4;

    printf("\n===== Statistiques de l'année %d =====\n\n", annee);
    printf("  Nombre d'accidents : %d\n", info->ntot);
    printf("  Nombre de victimes : %d\n\n", victimes);
    afficher_ligne("Indemnes", info->n1, victimes);
    afficher_ligne("Tues", info->n2, victimes);
    afficher_ligne("Blesses graves", info->n3, victimes);
    afficher_ligne("Blesses legers", info->n4, victimes);
    if(info->n0 > 0){
        afficher_ligne("Non renseigne", info->n0, victimes);
    }
}

void choix_utilisateur(const Info tab[NB_ANNEES]){
    int choix, i = 0;

    while(1){
        printf("\nVeuillez choisir une année entre %d et %d pour récupérer ses statistiques\n", ANNEE_MIN, ANNEE_MAX);
        printf("Ou bien 0 pour quitter : ");

        choix = lire_entier();

        if(choix == 0){
            return;
        }
        if(choix >= ANNEE_MIN && choix <= ANNEE_MAX){
            afficher_stats(choix, &tab[choix - ANNEE_MIN]);
            return;
        }

        /* saisie invalide */
        if(i == 0){
            printf("\nChoix invalide.\n");
        }
        else{
            printf("\nChoix invalide +%d.\n", i);
        }
        if(i >= 50){
            printf("Wow, ce type n'a rien d'autre à faire de sa journée\n");
        }
        i++;
    }
}