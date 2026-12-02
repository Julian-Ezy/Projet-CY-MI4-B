#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct chainonAge {
    int age;
    int total_count;

    // Combinaisons utiles pour les filtres croises
    int homme_conducteur, homme_passager, homme_pieton, homme_autretype;
    int femme_conducteur, femme_passager, femme_pieton, femme_autretype;
    int autregenre_conducteur, autregenre_passager, autregenre_pieton, autregenre_autretype;

    struct chainonAge *pnext;
}ChainonAge;

typedef struct
{
    choix_usagers = 1,
    choix_genre = 2
}Choix;

typedef struct
{
    Choix ModeChoisi;
    int filtre_usagers; // 0 = tous, 1 = conducteur, 2 = passager, 3 = piéton 
    int filtre_genre;    // 0 = tous, 1 = homme, 2 = femme, 3 = autre 
} FiltreChoix;



ChainonAge* CreationChainon(struct t) {
    ChainonAge *new = malloc(sizeof(ChainonAge));
    if (new == NULL) {
        printf("Erreur d'allocation memoire pour CreationChainon");
        exit(ERROR_ALLOCATION);
    }
    new->age = t.age;
    new->total_count = t.total_count;
    new->homme_conducteur = t.homme_conducteur
    new->homme_passager = t.homme_passager
    new->homme_pieton = t.homme_pieton
    new->homme_autretype = t.homme_autretype
    new->femme_conducteur = t.femme_conducteur
    new->femme_passager = t.femme_passager
    new->femme_pieton = t.femme_pieton
    new->femme_autretype = t.femme_autretype
    new->autregenre_conducteur = t.autregenre_conducteur
    new->autregenre_passager = t.autregenre_passager
    new->autregenre_pieton = t.autregenre_pieton
    new->autregenre_autretype = t.autregenre_autretype
    new->pnext = NULL;
    return new;
}

