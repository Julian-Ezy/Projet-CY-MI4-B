#include "projet.h"

void choix_utilisateur(.){
    int choix,verif,i = 0;

    printf("\n\n\n\n\n\n\n\n\n\n\n\nVeuillez choisir un age pour récupérer ses statistiques\n");
    printf("Ou bien 0 pour quitter\n");

    do {
        verif = scanf("%d", &choix);
        while(getchar() != '\n');
        if ( verif == 1){

            if(choix == 0){
              return;
            }

        

            if (choix >= 0 && choix <=150) { 
                printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
                afficher_stats(choix,.);
                return;
            } 
            else if (choix >=150){
                printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nIl n'y a aucune information disponible pour cette age\n");
                return;
            }

        } 
        if ((choix < 0 ) || (verif!=1 )){
            if (i == 0) {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide.\n");  
            } 
            else {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide +%d.\n", i); 
            }
            if(i >= 50){
                printf("\nWow, ce type n'a rien d'autre à faire de sa journée\n"); 
            }
            printf("\n\n\n\n\n\n\n\n\n\n\n\nVeuillez choisir une année entre 2005 et 2024 pour récupérer ses statistiques\n");
            printf("Ou bien 0 pour quitter\n");
            i++; 
        }
        
    }while((choix <0) || verif != 1);  
}
