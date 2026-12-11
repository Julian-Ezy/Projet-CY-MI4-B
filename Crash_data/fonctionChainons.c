#include "projet.h"

Vehicule *chercher_vehicule(Vehicule **tete, int idv, int purpose) {
    Vehicule *p = *tete;
    Vehicule *precedent = NULL;

    // on avance tant que les âges sont <
    while(p != NULL && p->idv < idv){
        precedent = p;
        p = p->suivant;
    }

    // si trouvé : on renvoie le chaînon 
    if(p != NULL && p->idv == idv){
        return p;
    }

    // pas trouvé : on crée un chaînon 
    Vehicule *nouveau = malloc(sizeof(Vehicule));

    if (nouveau == NULL) {
      fprintf(stderr, "Erreur : mémoire insuffisante.\n");
     exit(1);
    }

    nouveau->idv = idv;
    nouveau->purpose = purpose;
    nouveau->Vi = NULL;
    nouveau->suivant = p;

    // si jamais il n'y a pas de precedent on le met en premier
    if(precedent == NULL){
        *tete = nouveau;
    }
    else{ // sinon on le met à la suite
        precedent->suivant = nouveau;
    }
    return nouveau; // on renvoie la liste chainée avec le curseur sur notre chainon qu'on vient de créer, pour l'utiliser directement quand on le récup
}

Victime *chercher_victime(Victime **tete, int type,int genre, int age, int severity){// On compte les victimes déjà présentes
    int n = 1; 
    Victime *p = *tete;
    Victime *precedent = NULL;

    while (p != NULL) { 
        // tant qu'il y a une victime, on fait +1 au numéro de la victime 
        // si il n'y en a pas alors on garde n = 1, car c'est la première victime
        n++; 
        precedent = p;
        p = p->suivant; // on déplace le curseur au chainon d'après
    }

    // Création de la nouvelle victime
    Victime *nouveau = malloc(sizeof(Victime));

    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
        exit(1);
    }

    nouveau->n = n;
    nouveau->type = type;
    nouveau->genre = genre;
    nouveau->age = age;
    nouveau->severity = severity;
    nouveau->suivant = NULL;

    if (precedent == NULL){
        *tete = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}