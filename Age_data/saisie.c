#include "projet.h"

/* Lit un entier au clavier (même principe que scanf + vidage du buffer).
   Retourne 1 si un nombre a été lu, 0 sinon.
   Si la saisie est fermée (Ctrl+D), on quitte le programme proprement
   au lieu de boucler à l'infini. */
int lire_entier(int *n){
    int verif, c;

    verif = scanf("%d", n);
    if(verif == EOF){
        printf("\nFin de la saisie. Au revoir !\n");
        exit(0);
    }
    while((c = getchar()) != '\n' && c != EOF);   // vide le reste de la ligne
    return verif;
}