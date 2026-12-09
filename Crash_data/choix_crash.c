#include "projet.h"

void choix_crash(AVL *tete,char *fichier){
    int verif,i = 0;
    int year, id;
    
    if(tete == NULL){
        printf("Aucune donnée d'âge exploitable dans ce fichier.\n");
        return;
    }

    printf("\n\n\n\n\n\n\n\n\n\n\n\nVeuillez choisir une année entre 2005 et 2024 et ensuite un numéro d'accident pour récupérer ses statistiques :\n\n");

    do {
        verif = scanf("%d", &year); 
        while(getchar() != '\n');
        if((year < 2005 || year >2024) || (verif!=1 )){
            if (i == 0) {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide.\n");  
            } 
            else {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide +%d.\n", i); 
            }
            if(i >= 50){
                printf("\nWow, ce type n'a rien d'autre à faire de sa journée\n"); 
            }
            printf("\n\n\n\n\n\n\n\n\n\n\n\nVeuillez choisir une année entre 2005 et 2024  :\n\n");

            i++; 
        }
        
    }while((year <2005 || year >2024 ) || verif != 1); 

    do {
        verif = scanf("%d", &id); 
        while(getchar() != '\n');
        if( id < 1  || (verif!=1 )){
            if (i == 0) {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide.\n");  
            } 
            else {
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\nChoix invalide +%d.\n", i); 
            }
            if(i >= 50){
                printf("\nWow, ce type n'a rien d'autre à faire de sa journée\n"); 
            }
            printf("\n\n\n\n\n\n\n\n\n\n\n\nVeuillez choisir un numéro d'accident pour récupérer ses statistiques :\n\n");

            i++; 
        }
        
    }while( id < 1 || verif != 1); 

    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    verifchoix_crash(tete,fichier,year,id);
    return;
     
}
