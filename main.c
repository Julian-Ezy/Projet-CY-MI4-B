#include "projet.h"

int main(int argc, char *argv[]){
    Info tab[NB_ANNEES];     // une case par année 
    Age *tete1;               // tête de la liste chaînée des âges 
    AVL *tete2;               // tête de l'AVL
    int noage;
    int n = 0,verif;

    // usage : ./crashTech YEAR_DATA data.csv  ou  ./crashTech AGE_DATA data.csv ou ./crashTech CRASH_DATA data.csv
    if(argc != 3){
        fprintf(stderr, "Erreur : usage : %s YEAR_DATA|AGE_DATA fichier.csv\n", argv[0]);
        return 1;
    }

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        printf("\n\nLancement du programme\n\n");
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
    }

    else if(strcmp(argv[1], "AGE_DATA") == 0){
        printf("\n\nLancement du programme\n\n");
        tete1 = charger_ages(argv[2], &noage);   // lecture du csv, une seule fois
        choix_age(tete1, noage);
        do{
            printf("\nVoulez vous quitter le programme ?\n");
            printf("\nTapez \"1\" si oui et \"2\" sinon : ");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
            if ( n == 2  && verif == 1){
                choix_age(tete1, noage);
            }
        }while( (n != 1 ) || verif != 1);
        liberer_age(tete1);                        // on libère tous les chaînons
    }

    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        printf("\n\nLancement du programme\n\n");
        tete2 = charger_crash(argv[2]);
        choix_crash(tete2,argv[2]);
        do{
            printf("\nVoulez vous quitter le programme ?\n");
            printf("\nTapez \"1\" si oui et \"2\" sinon : ");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
            if ( n == 2  && verif == 1){
                choix_crash(tete2,argv[2]);
            }
        }while( (n != 1 ) || verif != 1);
        // ne pas oublier de free ici
    }
    else{
        fprintf(stderr, "Erreur : mode '%s' inconnu (YEAR_DATA, AGE_DATA ou CRASH_DATA).\n", argv[1]);
        return 1;
    }
    printf("\n\n\n\n\n\n\n\nAu revoir !\n\n");

    return 0;
}