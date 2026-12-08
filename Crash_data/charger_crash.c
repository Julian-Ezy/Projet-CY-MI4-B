#include "projet.h"
//Le plus dur je pense, il faut qu'on ouvre le fichier, récupère les infos d'une ligne, et que on fasse tout les créations dans la boucle de la ligne
// créer AVL, avec le trie gauche droite en fonction de l'ida qu'on fait avec le year et id de la meme manière que dans verifchoix
// à chaque ajout d'un fils/noeud on met la valeur du ida on fait l'eq avec la formule classique 
// ensuite on fait une boucle qui rentre dans la liste chainées avec le meme ida, qui fait la liste chainées en recherchant les id vehicule et en les ajoutants de la meme manière que 
// la creation du chainon dans charger_age,


// parcourir le fichier pour avoir les infos des victimes (1 fois car 1 ligne = 1 victimes)
// le faire pour chaque vehicule id (ne pas oublier de recup le purpose)
// le faire 1 fois pour avoir les ida
//
AVL *charger_crash(char *fichier){
    FILE *f = fopen(fichier, "r");
    AVL *tete = NULL;

    fclose(f);
    return tete;
}