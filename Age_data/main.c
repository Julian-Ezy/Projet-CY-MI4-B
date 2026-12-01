#include "projet.h"

int main(int argc, char *argv[]){
    .
    int n = 0,verif;

    // usage : ./crashTech AGE_DATA data.csv 
    if(argc != 3){
        fprintf(stderr, "Erreur : usage : %s AGE_DATA fichier.csv\n", argv[0]);
        return 1;
    }
    if(strcmp(argv[1], "AGE_DATA") != 0){
        fprintf(stderr, "Erreur : mode '%s' non disponible (seul AGE_DATA est implémenté).\n", argv[1]);
        return 1;
    }

    charger_stats(argv[2], .);   // lecture du csv, une seule fois 
    choix_utilisateur(.);

    do{
        printf("\nVoulez vous quitter le programme ?\n");
        printf("\nTapez \"1\" si oui et \"2\" sinon : ");
        verif = scanf("%d",&n); 
        while(getchar() != '\n'); 
        if ( n == 2  && verif == 1){ 
            choix_utilisateur(.);
        }
      
    }while( (n != 1 ) || verif != 1); 

    printf("\nAu revoir !\n\n");
    return 0;
} 