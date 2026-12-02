#include "projet.h"

void charger_stats(const char *fichier, Info tab[NB_ANNEES]){
    FILE *f = fopen(fichier, "r");
    char ligne[256];
    int annee, type_utilisateur, genre, anneeNaissance;
    int choix1, choix2;
    /*int homme_conducteur, homme_passager, homme_pieton, homme_autretype;
    int femme_conducteur, femme_passager, femme_pieton, femme_autretype;
    int autregenre_conducteur, autregenre_passager, autregenre_pieton, autregenre_autretype;*/
    int verif;
    int numero = 1;              // numéro de la ligne lue 
    int age = annee - anneeNaissance;

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    // vérif de l'en-tête 
    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL) // on met la ligne dans une variable "ligne" pour l'exploiter plus tard
    {
        numero++;
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;             // si ligne vide, refaire la boucle à la ligne d'après
        }

        // On lit year, user_type, gender, birth_year 
        // "%*[^;]" saute une colonne qu'on n'utilise pas 
        verif = sscanf(ligne, "%d;%*[^;];%*[^;];%*[^;];%d;%*[^;];%d;%d", &annee, &type_utilisateur, &genre, &anneeNaissance;); // on récup les infos de la ligne en sautant ceux qu'on veut pas 
        if(verif != 4){      // verifie la précense des 4 informations qu'on a besoin
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){     // vérifie que l'année soit bien dans l'intervalle que l'on souhaite
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n",numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }
        if(type_utilisateur < 0 || type_utilisateur > 3){ // si jamais le numéro du type_utilisateur n'est pas 1 = conducteur ou 2 = passager ou 3 = pieton, il y a 0 aussi pour autre
            fprintf(stderr, "Erreur : ligne %d, le type_utilisateur %d n'est pas 1 = conducteur ou 2 = passager ou 3 = pieton.\n",   numero, type_utilisateur);
            exit(1);
        }
        if(genre < 0 || genre > 2){ // vérifie que le genre soit bien dans l'intervalle que l'on souhaite
            fprintf(stderr, "Erreur : ligne %d, le genre %d invalide.\n", numero, genre);
            exit(1);
        }
        if(anneeNaissance < 1903 || anneeNaissance > 2026){ // vérifie que l'age soit bien dans l'intervalle que l'on souhaite; 1903 car le mac c'est 123 ans
            fprintf(stderr, "Erreur : ligne %d, l age %d est invalide.\n", numero, anneeNaissance);
            exit(1);
        }
    }

        if(...) //un homme
        {
            switch(type_utilisateur)
            {
                case 0: tab[j].n1++; break;
                case 1: tab[j].n2++; break;
                case 2: tab[j].n3++; break;
                case 3: tab[j].n4++; break;
            }
            
            switch(genre)
            {
                case 1: tab[j].n1++; break;
            }

            switch(age)
            {
                for(int i = 0; i<123; i++)      // une boucle for pour chaque age de 0 à 123
                {
                    case i: tab[j].ni++; break;
                }
            }
        }
        if(...) //femme
        {
            switch(type_utilisateur)
            {
                case 0: tab[j].n1++; break;
                case 1: tab[j].n2++; break;
                case 2: tab[j].n3++; break;
                case 3: tab[j].n4++; break;
            }
            
            switch(genre)
            {
                case 2: tab[j].n3++; break;
            }

            switch(age)
            {
                for(int i = 0; i<123; i++)      // une boucle for pour chaque age de 0 à 123
                {
                    case i: tab[j].ni++; break;
                }
            }
            if(...) //autre
        {
            switch(type_utilisateur)
            {
                case 0: tab[j].n1++; break;
                case 1: tab[j].n2++; break;
                case 2: tab[j].n3++; break;
                case 3: tab[j].n4++; break;
            }
            
            switch(genre)
            {
                case 0: tab[j].n0++; break;
            }

            switch(age)
            {
                for(int i = 0; i<123; i++)      // une boucle for pour chaque age de 0 à 123
                {
                    case i: tab[j].ni++; break;
                }
            }
        }

    fclose(f);
}