#include "projet.h"

Parametre parametre_menu(){
    int verif, n;
    Parametre t;

    do{
        // on repart de zéro à chaque tour (sinon t.n2 s'additionne si on refuse les paramètres)
        t.n = 0;
        t.age = 0;
        t.n1 = 0;
        t.n2 = 0;
        printf("\n\n\n\n\n\n\n\n\nChoisissez les paramètres pour lesquels vous souhaitez obtenir des statistiques\n\n");
        printf("\n---------- PARAMETRES --------- \n\n");

        do{
            printf(" Paramètre 1 : Si vous voulez selectionner un age tapez \"1\", tous les ages tapez \"2\" : \n\n");
            verif = scanf("%d",&t.n);
            while(getchar() != '\n');
        }while((t.n != 1 && t.n != 2) || verif != 1);

        if(t.n == 1){
            do{
                printf("Tapez un age (entre 0 et %d) :\n", AGE_MAX);
                verif = scanf("%d",&t.age);
                while(getchar() != '\n');
            }while((t.age < 0 || t.age > AGE_MAX) || verif != 1);
        }

        do{
            printf("\n Paramètre 2 : Si vous voulez selectionner les hommes tapez \"1\", les femmes tapez \"2\", tout le monde tapez \"0\"\n\n");
            verif = scanf("%d",&t.n1);
            while(getchar() != '\n');
        }while((t.n1 < 0 || t.n1 > 2) || verif != 1);

        do{
            printf ("\n Paramètre 3 : Voulez-vous selectionner les conducteurs ?\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n\n");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 1;
        }
        do{
            printf ("\n Paramètre 3 : Voulez-vous selectionner les passagers ?\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n\n");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 2;
        }
        do{
            printf ("\n Paramètre 3 : Voulez-vous selectionner les pietons ?\n\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 4;
        }

        //  Confirmation si jamais l'utilisateur n'est pas sur ou bien qu'il y a eu une erreur
        do{
            printf("\n\nLes paramètres vous conviennent ils ?\n");
            printf("Si oui saisir 1, sinon 0\n");
            verif = scanf("%d",&n);
            while(getchar() != '\n');
        } while((n != 1 && n != 0) || verif != 1);

    }while(n == 0 );

    return t;
}