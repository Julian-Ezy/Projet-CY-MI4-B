#include "projet.h"

// on cherche le chaînon de l'âge en paramètre dans la liste
// s'il n'existe pas, on le crée à la bonne place
// on passe l'adresse de la tête (Age **) car la tête peut changer
Age *chercher_age(Age **tete, int age){
    Age *p = *tete;
    Age *precedent = NULL;

    // on avance le curseur tant que les âges sont plus petits
    while(p != NULL && p->age < age){
        precedent = p;
        p = p->suivant;
    }

    // si un chainon avec l'age existe deja on le renvoie
    if(p != NULL && p->age == age){
        return p;
    }

    // si il existe pas on le créer
    Age *nouveau = malloc(sizeof(Age));

    if (nouveau == NULL) {
      fprintf(stderr, "Erreur : mémoire insuffisante.\n");
     exit(1);
    }
    // on met tout à 0
    nouveau->suivant = NULL;

    for (int i = 0; i < NB_TYPES; i++) {
        for (int j = 0; j < NB_GENRES; j++) {
            nouveau->nb[i][j] = 0;
        }
    }
    nouveau->age = age; // sauf le age 
    nouveau->suivant = p;

    // si jamais il n'y a pas de precedent alors la liste est vide et on le met en premier
    if(precedent == NULL){
        *tete = nouveau;
    }
    else{ // sinon on le met à la suite 
        precedent->suivant = nouveau;
    }
    return nouveau; // on renvoie la liste chainée avec le curseur sur notre chainon qu'on vient de créer, pour l'utiliser directement quand on le récup
}
