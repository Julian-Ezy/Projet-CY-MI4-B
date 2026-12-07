#include "projet.h"

int main(int argc, char *argv[]){
    Info tab[NB_ANNEES];     /* tableau statique : une case par année */
    Age *tete;               /* tête de la liste chaînée des âges */
    int inconnus;
    int n = 0,verif;

    // usage : ./crashTech YEAR_DATA data.csv  ou  ./crashTech AGE_DATA data.csv
    if(argc != 3){
        fprintf(stderr, "Erreur : usage : %s YEAR_DATA|AGE_DATA fichier.csv\n", argv[0]);
        return 1;
    }

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        charger_stats(argv[2], tab);   // lecture du csv, une seule fois
        choix_utilisateur(tab);

        do{
            printf("\nVoulez vous quitter le programme ?\n");
            printf("\nTapez \"1\" si oui et \"2\" sinon : ");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
            if ( n == 2  && verif == 1){
                choix_utilisateur(tab);
            }

        }while( (n != 1 ) || verif != 1);

        printf("\nAu revoir !\n\n");
    }
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        tete = charger_ages(argv[2], &inconnus);   // lecture du csv, une seule fois
        choix_age(tete, inconnus);

        do{
            printf("\nVoulez vous quitter le programme ?\n");
            printf("\nTapez \"1\" si oui et \"2\" sinon : ");
            verif = lire_entier(&n);
            if ( n == 2  && verif == 1){
                choix_age(tete, inconnus);
            }

        }while( (n != 1 ) || verif != 1);

        liberer_ages(tete);                        // on libère tous les chaînons
        printf("\nAu revoir !\n\n");
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        fprintf(stderr, "Erreur : le mode CRASH_DATA n'est pas encore implémenté.\n");
        return 1;
    }
    else{
        fprintf(stderr, "Erreur : mode '%s' inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA).\n", argv[1]);
        return 1;
    }

    return 0;
}