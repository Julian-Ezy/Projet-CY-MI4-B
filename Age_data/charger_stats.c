#include "projet.h"

void charger_stats(const char *fichier, Info tab[NB_ANNEES]){
    FILE *f = fopen(fichier, "r");
    char ligne[256];
    int choix1, choix2;
    int homme_conducteur, homme_passager, homme_pieton, homme_autretype;
    int femme_conducteur, femme_passager, femme_pieton, femme_autretype;
    int autregenre_conducteur, autregenre_passager, autregenre_pieton, autregenre_autretype;
    int verif;
    int numero = 1;               // numéro de la ligne lue 

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    // tous les compteurs à 0 
    for(int i=0;i<19;i++){
        tab[i].ntot=0;
        tab[i].n1=0;
        tab[i].n2=0;
        tab[i].n3=0;
        tab[i].n4=0;
    }

    // vérif de l'en-tête 
    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL){ // on met la ligne dans une variable "ligne" pour l'exploiter plus tard
        numero++;
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;             // si ligne vide, refaire la boucle à la ligne d'après
        }

        // On lit year, collision_id et severity 
        // "%*[^;]" saute une colonne qu'on n'utilise pas 

        verif = sscanf(ligne, "%d;%d;%*[^;];%*[^;];%*[^;];%d", &annee, &id, &severity); // on récup les infos de la ligne en sautant ceux qu'on veut pas 
        if(verif != 3){      // verifie la précense des 3 informations qu'on a besoin
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){     // vérifie que l'année soit bien dans l'intervalle que l'on souhaite
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n",numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }
        if(id < 0 || id >= MAX_ID){ // si jamais le numéro d'identifiant dépasse notre constante (on a mit 1 million mais en soit on a jamais plus de environ 200 000)
            fprintf(stderr, "Erreur : ligne %d, collision_id %d trop grand (max %d).\n",   numero, id, MAX_ID - 1);
            exit(1);
        }
        if(severity < 0 || severity > 4){ // vérifie que la severity soit bien dans l'intervalle que l'on souhaite
            fprintf(stderr, "Erreur : ligne %d, severity %d invalide.\n", numero, severity);
            exit(1);
        }
        int j = annee - ANNEE_MIN;
        if (id > tab[j].ntot) {
            tab[j].ntot = id;
        }

        // +1 selon le cas
        switch(severity){
            case 1: tab[j].n1++; break;
            case 2: tab[j].n2++; break;
            case 3: tab[j].n3++; break;
            case 4: tab[j].n4++; break;
        }
    }

    fclose(f);
}