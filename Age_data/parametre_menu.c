#include "projet.h"

Parametre parametre_menu(void){
    int confirmation, verif, n;
    Parametre t;

    do{
        // on repart de zéro à chaque tour (sinon t.n2 s'additionne si on refuse les paramètres)
        t.n = 0;
        t.age = 0;
        t.n1 = 0;
        t.n2 = 0;

        printf("\n\n\n\n\n\n\n\n\n---------- PARAMETRES --------- \n");

        // ---- Paramètre 1 : un âge ou tous les âges ----
        do{
            printf(" Paramètre 1 : Si vous voulez selectionner un age tapez \"1\", tous les ages tapez \"2\" ? \n");
            verif = lire_entier(&t.n);
        }while((t.n != 1 && t.n != 2) || verif != 1);

        if(t.n == 1){
            do{
                printf("Tapez un age (entre 0 et %d) :\n", AGE_MAX_SAISIE);
                verif = lire_entier(&t.age);
            }while((t.age < 0 || t.age > AGE_MAX_SAISIE) || verif != 1);
        }

        // ---- Paramètre 2 : le genre ----
        do{
            printf(" Paramètre 2 : Si vous voulez selectionner les hommes tapez \"1\", les femmes tapez \"2\", tout le monde tapez \"0\"\n");
            verif = lire_entier(&t.n1);
        }while((t.n1 < 0 || t.n1 > 2) || verif != 1);

        // ---- Paramètre 3 : les types de personnes (si on répond non à tout : tous les types) ----
        do{
            printf ("Paramètre 3 : Voulez-vous selectionner les conducteurs ?\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n");
            verif = lire_entier(&n);
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 1;
        }
        do{
            printf ("Paramètre 3 : Voulez-vous selectionner les passagers ?\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n");
            verif = lire_entier(&n);
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 2;
        }
        do{
            printf ("Paramètre 3 : Voulez-vous selectionner les pietons ?\n");
            printf("Si oui saisir \"1\" sinon \"0\"\n");
            verif = lire_entier(&n);
        }while((n != 0 && n != 1) || verif != 1);
        if(n == 1){
            t.n2 = t.n2 + 4;
        }

        // ---- Confirmation ----
        do{
            printf("\n\nLes paramètres vous conviennent ils ?\n");
            printf("Si oui saisir 1, sinon 0\n");
            verif = lire_entier(&confirmation);
        } while((confirmation != 1 && confirmation != 0) || verif != 1);

    }while(confirmation == 0 );

    return t;
}