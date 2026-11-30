#include "projet.h"

int main(int argc, char *argv[]){
    Info tab[NB_ANNEES];     /* tableau statique : une case par année */
    int n = 0,verif;

    // usage : ./crashTech YEAR_DATA data.csv 
    if(argc != 3){
        fprintf(stderr, "Erreur : usage : %s YEAR_DATA fichier.csv\n", argv[0]);
        return 1;
    }
    if(strcmp(argv[1], "YEAR_DATA") != 0){
        fprintf(stderr, "Erreur : mode '%s' non disponible (seul YEAR_DATA est implémenté).\n", argv[1]);
        return 1;
    }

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
    return 0;
}