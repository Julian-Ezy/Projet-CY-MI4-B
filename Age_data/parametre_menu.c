#include "projet.h"

Parametre parametre_menu(){
int confirmation, verif,n;
Parametre t;
t.n = 0;
t.age = 0;
t.n1 = 0;
t.n2 = 0;

do{
        printf("\n\n\n\n\n\n\n\n\n---------- PARAMETRES --------- \n");
    do{
        printf (" Paramètre 1 : Si vous voulez selectionner un age tapez \"1\"ou une tranche d'age tapez \"2\" ? \n");
        verif = scanf("%d",&t.n);
        while(getchar() != '\n');
    }while((t.n != 1 && t.n != 2) || verif != 1);
    if(t.n=1){
        printf("Tapez un age :\n");
        verif =scanf("%d",&t.age);
        while(getchar() != '\n');
    }while((t.age<0 && t.age>123) || verif != 1);
    if(t.n=2){
        printf("Tapez une tranche d'age:\n");
        verif=scanf("%d",&t.age);
        while(getchar() != '\n');
    }while((t.age<0 && t.age >123) || verif != 1);

    }

    do{
        printf (" Paramètre 2 : Si vous voulez selectionner les hommes tapez \"1\", sinon tapez 0");
        verif = scanf("%d",&t.n);
        while(getchar() != '\n');
    }while((n != 0 && n != 1 && n!=3) || verif != 1);

    do{
        printf ("Paramètre 3 : Voulez-vous selectionner les conducteurs ?\n");
        printf("Si oui saisir \"1\" sinon \"0\"");
        verif = scanf("%d",&n);
        while(getchar() != '\n');
    }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 1;
            n=0;
        }
    do{
        printf ("Paramètre 3 : Voulez-vous selectionner les passagers ?\n");
        printf("Si oui saisir \"1\" sinon \"0\"");
        verif = scanf("%d",&n);
        while(getchar() != '\n');
    }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 2;
            n=0;
        }
    do{
        printf ("Paramètre 3 : Voulez-vous selectionner les pietons ?\n");
        printf("Si oui saisir \"1\" sinon \"0\"");
        verif = scanf("%d",&n);
        while(getchar() != '\n');
    }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 4;
            n=0;
        }

        
        
    

    do{
        printf("\n\n\n\n\n\n\n\n\n\nUn QCM contient 5 questions et 4 propositions chacune");
        printf("\n\nLes paramètres vous conviennent ils ?\n");
        printf("Si oui saisir 1, sinon 0\n");
        verif = scanf("%d",&confirmation);
        while(getchar() != '\n');
    } while((confirmation != 1 && confirmation != 0) || verif != 1);
}while(confirmation == 0 );
return t;
}