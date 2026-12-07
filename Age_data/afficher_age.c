#include "projet.h"

#define LARGEUR_BARRE 40      /* longueur max d'une barre */

/* Nombre de personnes d'un chaînon qui passent les filtres :
   t->n1 = genre (0 = tous, 1 = hommes, 2 = femmes)
   t->n2 = types (1 conducteurs + 2 passagers + 4 pietons, 0 = tous) */
static int compter(const Age *a, const Parametre *t){
    int total = 0;
    int ty, ge;
    int type_ok, genre_ok;

    for(ty = 0; ty < NB_TYPES; ty++){
        /* ty = 1, 2, 3 correspond aux bits 1, 2, 4 de t->n2 */
        type_ok = (t->n2 == 0) || (ty != 0 && (t->n2 & (1 << (ty - 1))) != 0);
        for(ge = 0; ge < NB_GENRES; ge++){
            genre_ok = (t->n1 == 0) || (t->n1 == ge);
            if(type_ok && genre_ok){
                total += a->nb[ty][ge];
            }
        }
    }
    return total;
}

void afficher_ages(const Age *tete, const Parametre *t, int inconnus){
    const Age *a;
    static const char *nom_types[NB_TYPES]   = {"Autres", "Conducteurs", "Passagers", "Pietons"};
    static const char *nom_genres[NB_GENRES] = {"Autres", "Hommes", "Femmes"};
    int total = 0;      /* population filtrée, tous ages : base des pourcentages */
    int dans = 0;       /* personnes de l'age choisi (ou de tous les ages) */
    int max = 0;        /* plus grand effectif d'une ligne (échelle des barres) */
    int nb, l, k;
    double pourcent;

    /* 1er passage : on calcule le total et le max */
    for(a = tete; a != NULL; a = a->suivant){
        nb = compter(a, t);
        total += nb;
        if(t->n == 2 || a->age == t->age){
            dans += nb;
            if(nb > max){
                max = nb;
            }
        }
    }

    /* rappel des paramètres */
    printf("\n===== Pyramide des ages =====\n");
    if(t->n == 1){
        printf("  Age : %d\n", t->age);
    }
    else{
        printf("  Age : tous\n");
    }
    printf("  Genre : %s\n", t->n1 == 0 ? "tous" : nom_genres[t->n1]);
    printf("  Types : ");
    if(t->n2 == 0){
        printf("tous");
    }
    else{
        for(k = 1; k < NB_TYPES; k++){
            if(t->n2 & (1 << (k - 1))){
                printf("%s ", nom_types[k]);
            }
        }
    }
    printf("\n");

    if(dans == 0){
        printf("\n  Aucune donnée pour ces paramètres.\n");
        return;
    }

    /* 2e passage : une ligne par age */
    printf("\n  Age  | Pourcentage\n");
    for(a = tete; a != NULL; a = a->suivant){
        nb = compter(a, t);
        if((t->n == 1 && a->age != t->age) || nb == 0){
            continue;
        }
        pourcent = 100.0 * nb / total;
        l = nb * LARGEUR_BARRE / max;       /* longueur de la barre */
        if(l == 0){
            l = 1;
        }
        printf("  %3d  | %6.2f %% ", a->age, pourcent);
        for(k = 0; k < l; k++){
            putchar('#');
        }
        printf("\n");
    }

    printf("\n  Population filtrée (tous ages) : %d personnes (100 %%).\n", total);
    printf("  Dans l'affichage ci-dessus : %d personnes (%.2f %%).\n", dans, 100.0 * dans / total);
    printf("  %d personnes ignorées : année de naissance non renseignée.\n", inconnus);
}