#include <string.h>
#include "projet.h"

#define MAX_ID 1000000   /* plus grand collision_id accepté (+1) */

/* vu[i][id] vaut 1 si l'accident "id" de l'année i a déjà été compté.
   Le fichier est mélangé : un même accident apparaît sur plusieurs lignes
   éloignées (une ligne par victime), il faut donc retenir les id déjà vus. */
static char vu[NB_ANNEES][MAX_ID];

void charger_stats(const char *fichier, Info tab[NB_ANNEES]){
    FILE *f = fopen(fichier, "r");
    char ligne[256];
    int annee, id, gravite, i;
    int nb;
    int numero = 1;               /* numéro de la ligne lue (1 = en-tête) */

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    /* tous les compteurs à 0 */
    memset(tab, 0, NB_ANNEES * sizeof(Info));

    /* première ligne : l'en-tête */
    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL){
        numero++;
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;             /* ligne vide */
        }

        /* On lit year, collision_id et severity (6e colonne) ;
           %*[^;] saute une colonne qu'on n'utilise pas */
        nb = sscanf(ligne, "%d;%d;%*[^;];%*[^;];%*[^;];%d", &annee, &id, &gravite);
        if(nb != 3){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n",
                    numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }
        if(id < 0 || id >= MAX_ID){
            fprintf(stderr, "Erreur : ligne %d, collision_id %d trop grand (max %d).\n",
                    numero, id, MAX_ID - 1);
            exit(1);
        }
        if(gravite < 0 || gravite > 4){
            fprintf(stderr, "Erreur : ligne %d, gravité %d invalide.\n", numero, gravite);
            exit(1);
        }

        i = annee - ANNEE_MIN;    /* 2005 -> case 0, 2024 -> case 19 */

        /* nouvel accident ? */
        if(vu[i][id] == 0){
            vu[i][id] = 1;
            tab[i].ntot++;
        }

        /* une victime de plus selon sa gravité */
        switch(gravite){
            case 1: tab[i].n1++; break;
            case 2: tab[i].n2++; break;
            case 3: tab[i].n3++; break;
            case 4: tab[i].n4++; break;
            default: tab[i].n0++; break;
        }
    }

    fclose(f);
}