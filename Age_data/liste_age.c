#include "projet.h"

/* Cherche le chaînon de l'âge "age" dans la liste (triée par âge croissant).
   S'il n'existe pas, on le crée à la bonne place. Retourne le chaînon.
   On passe l'adresse de la tête (Age **) car la tête peut changer
   quand on insère l'âge le plus petit. */
Age *chercher_age(Age **tete, int age){
    Age *courant = *tete;
    Age *precedent = NULL;
    Age *nouveau;

    /* on avance tant que les âges sont plus petits que celui cherché */
    while(courant != NULL && courant->age < age){
        precedent = courant;
        courant = courant->suivant;
    }

    /* trouvé : on renvoie le chaînon existant */
    if(courant != NULL && courant->age == age){
        return courant;
    }

    /* pas trouvé : on crée un chaînon (calloc met tous les compteurs à 0) */
    nouveau = calloc(1, sizeof(Age));
    if(nouveau == NULL){
        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
        exit(1);
    }
    nouveau->age = age;
    nouveau->suivant = courant;

    /* on le relie : en tête de liste, ou après "precedent" */
    if(precedent == NULL){
        *tete = nouveau;
    }
    else{
        precedent->suivant = nouveau;
    }
    return nouveau;
}

/* Libère tous les chaînons de la liste */
void liberer_ages(Age *tete){
    Age *suivant;

    while(tete != NULL){
        suivant = tete->suivant;    /* on garde le suivant avant de libérer */
        free(tete);
        tete = suivant;
    }
}