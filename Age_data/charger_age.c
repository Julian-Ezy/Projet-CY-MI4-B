#include "projet.h"

// lit le csv et construit la liste chaînée des âges (un chaînon = 1 age).
// noage = nbr de lignes ignorées car l'année de naissance n'est pas renseignée (0000 dans le csv).
Age *charger_age(char *fichier, int *noage){
    FILE *f = fopen(fichier, "r");
    Age *tete = NULL;  
    Age *chainon;
    char ligne[256];
    int annee, type, genre, naissance, age;
    int verif;
    int numero = 1;               // numéro de la ligne lue

    *noage = 0;

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    // vérif de l'en-tête
    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL){
        numero++;
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;             
        }

        verif = sscanf(ligne, "%d;%*[^;];%*[^;];%*[^;];%d;%*[^;];%d;%d",&annee, &type, &genre, &naissance);
        if(verif != 4){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n",numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }

        // année de naissance non renseignée
        if(naissance == 0){
            (*noage)++; 
            continue;
        }

        age = annee - naissance;  // age au moment de l'accident
        if(naissance < 0 || age < 0){
            fprintf(stderr, "Erreur : ligne %d, année de naissance %d invalide.\n", numero, naissance);
            exit(1);
        }

        // valeurs inattendues : rangées dans la case 0 ("autre")
        if(type < 1 || type > 3){
            type = 0;
        }
        if(genre < 1 || genre > 2){
            genre = 0;
        }

        chainon = chercher_age(&tete, age);   // on récupère le chaînon de cet âge dans la liste
        chainon->nb[type][genre]++;           // +1 dans ce chainon pour ce "type" et "genre"
    }

    fclose(f);
    return tete;
}