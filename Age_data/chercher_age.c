#include "projet.h"

// on cherche le chaînon de l'âge en paramètre dans la liste 
// s'il n'existe pas, on le crée à la bonne place. 
// on passe l'adresse de la tête (Age **) car la tête peut changer
Age *chercher_age(Age **tete, int age){
    Age *courant = *tete;
    Age *precedent = NULL;

    // on avance tant que les âges sont plus <
    while(courant != NULL && courant->age < age){
        precedent = courant;
        courant = courant->suivant;
    }

    // si trouvé : on renvoie le chaînon 
    if(courant != NULL && courant->age == age){
        return courant;
    }

    // pas trouvé : on crée un chaînon 
    Age *nouveau = malloc(sizeof(Age));

    if (nouveau == NULL) {
      fprintf(stderr, "Erreur : mémoire insuffisante.\n");
     exit(1);
    }

    nouveau->age = -1;
    nouveau->suivant = NULL;

    for (int i = 0; i < NB_TYPES; i++) {
        for (int j = 0; j < NB_GENRES; j++) {
            nouveau->nb[i][j] = 0;
        }
    }
    nouveau->age = age;
    nouveau->suivant = courant;

    // si jamais il n'y a pas de precedent on le met en premier
    if(precedent == NULL){
        *tete = nouveau;
    }
    else{ // sinon on le met à la suite
        precedent->suivant = nouveau;
    }
    return nouveau; // on renvoie la liste chainée avec le curseur sur notre chainon qu'on vient de créer, pour l'utiliser directement quand on le récup
}
