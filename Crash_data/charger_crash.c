#include "projet.h"

AVL *charger_crash(char *fichier){
    FILE *f = fopen(fichier, "r");
    AVL *tete = NULL;
    AVL *accident = NULL;
    Vehicule *vehicule = NULL;
    char ligne[256];
    char n[13];
    int annee, type, genre, naissance, age, severity, purpose, id, idv;
    int verif;
    int numero = 1;               // numéro de la ligne lue
    int h=0;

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

        verif = sscanf(ligne, "%d;%d;%d;%*[^;];%d;%d;%d;%d;%d;",&annee, &id, &idv, &type, &severity, &genre, &naissance, &purpose);
        if(verif != 8){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n", numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }
        if(id < 0 || id > 99999999){
            fprintf(stderr, "Erreur : ligne %d, accident %d n'est pas valide\n", numero, id);
            exit(1);
        }
        if(idv < 0 || idv > 100){
            fprintf(stderr, "Erreur : ligne %d, id du vehicule %d n'est pas valide\n", numero, idv);
            exit(1);
        }
        // valeurs inattendues : devienne 0 pour non renseignée ou -1 si 0 peut etre utilisé
        if(type < 1 || type > 3){
            type = 0;
        }
        if(severity < 1|| severity > 4){
            severity = 0;
        }
        
        if(genre < 1 || genre > 2){
            genre = 0;
        }
        
        age = annee - naissance;  // age au moment de l'accident
        if(naissance < 0 || age < 0 || age > 150){ // defois la naissance est 0000 car on sait pas
            age = -1;
        }
        if( purpose < 1 || purpose > 5){ // 0 = non renseigné, 1 = travail, 2 = école, 3 = courses, 4 = deplacement pro, 5 = loisir 
            purpose = 0;
        }

        sprintf(n,"%d%08d", annee, id);
        tete = insertionAVL(tete, n, &h);
        accident = rechercherNoeudChar(tete, n);
        if (accident == NULL) {
            printf("ERREUR : accident NULL, id = %s\n", n);
            exit(1);
        } 
        vehicule = chercher_vehicule(&accident->Ve, idv, purpose);
        chercher_victime(&vehicule->Vi, type, genre, age, severity);
    }
    fclose(f);
    return tete;
}