#include "projet.h"

#define LARGEUR_BARRE 40      // longueur max d'une barre 

    int compter(const Age *a, const Parametre *t){
    int total = 0;
    int type_ok, genre_ok;

    for (int i = 0; i < NB_TYPES; i++) { 
        type_ok =  (i == 1 && (t->n2 == 1 || t->n2 == 3 || t->n2 == 5 || t->n2 == 7))
                || (i == 2 && (t->n2 == 2 || t->n2 == 3 || t->n2 == 6 || t->n2 == 7))
                || (i == 3 && (t->n2 == 4 || t->n2 == 5 || t->n2 == 6 || t->n2 == 7));
        for (int j = 0; j < NB_GENRES; j++) {
            genre_ok = (t->n1 == 0) || (t->n1 == j);
            if (type_ok && genre_ok) {
                total += a->nb[i][j];
            }
        }
    }
    return total;
    }

void afficher_ages(const Age *tete, const Parametre *t, int noage){
    const Age *a;
    static const char *nom_types[NB_TYPES]   = {"Autres", "Conducteurs", "Passagers", "Pietons"};
    static const char *nom_genres[NB_GENRES] = {"Autres", "Hommes", "Femmes"};
    int total = 0;      // population filtrée, tous ages : base des pourcentages 
    int dans = 0;       // personnes de l'age choisi (ou de tous les ages) 
    int max = 0;        // plus grand effectif d'une ligne (échelle des barres) 
    int nb, l, k;
    double pourcent;

    // 1er passage : on calcule le total et le max 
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

    // rappel des paramètres à l'affichage des stats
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
    printf("  %d personnes ignorées : année de naissance non renseignée.\n", noage);
}