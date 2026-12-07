#include "projet.h"

/* Lit le csv et construit la liste chaînée des âges (un chaînon par âge).
   inconnus = nombre de lignes ignorées car l'année de naissance n'est pas
   renseignée (valeur 0000 dans le csv). Retourne la tête de liste. */
Age *charger_ages(const char *fichier, int *inconnus){
    FILE *f = fopen(fichier, "r");
    Age *tete = NULL;
    Age *chainon;
    char ligne[256];
    int annee, type, genre, naissance, age;
    int verif;
    int numero = 1;               // numéro de la ligne lue

    *inconnus = 0;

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
            continue;             // ligne vide
        }

        // On lit year (col 1), user_type (col 5), gender (col 7), birth_year (col 8).
        // "%*[^;]" saute une colonne qu'on n'utilise pas.
        verif = sscanf(ligne, "%d;%*[^;];%*[^;];%*[^;];%d;%*[^;];%d;%d",
                       &annee, &type, &genre, &naissance);
        if(verif != 4){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n",
                    numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }

        // année de naissance non renseignée : on ne peut pas calculer l'âge
        if(naissance == 0){
            (*inconnus)++;
            continue;
        }

        age = annee - naissance;  // âge au moment de l'accident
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

        chainon = chercher_age(&tete, age);   // le chaînon de cet âge
        chainon->nb[type][genre]++;           // une personne de plus
    }

    fclose(f);
    return tete;
}