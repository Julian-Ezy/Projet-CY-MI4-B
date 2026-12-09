#include "projet.h"

void verifchoix_crash(AVL* tete,char *fichier,int year,int id){
    FILE *f = fopen(fichier, "r");
    char ligne[256];
    int numero = 1,verif, yearverif, idverif, ok = 0;
    char n[13];

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL){
        numero++;

        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;
        }

        // On récupère l'année et l'id en sautant les colonnes inutilisées

        verif = sscanf(ligne, "%d;%d", &yearverif, &idverif);

        if(verif != 2){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }

        if (yearverif == year && idverif == id) {
            ok = 1;
        }
    }

    fclose(f);

    if(!ok){
        fprintf(stderr, "Erreur : collision_id %d pour l'année %d n'existe pas\n", id, year);
        exit(1);
    }

    sprintf(n,"%d%08d", year, id);
    afficher_crash(tete,n);
}