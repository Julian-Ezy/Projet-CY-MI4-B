#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct chainonAge {
    int age;
    int total_count;

    // Types d'usagers  
    int conducteur_count;     
    int passager_count;  
    int pieton_count; 

    // Genres 
    int homme_count;       
    int femme_count;     
    int autregenre_count;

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
} FiltreConfig;

ChainonAge* CreationChainon(int age) {
    ChainonAge *new = malloc(sizeof(ChainonAge));
    if (nouv == NULL) {
        printf("Erreur d'allocation memoire pour CreationChainon");
        exit(ERROR_ALLOCATION);
    }
    new->age = age;
    new->pnext = NULL;
    return new;
}




