#include "projet.h"

// faire juste une recherche dans l'AVL avec le n renvoyé (l'id) et faire un affichage propre de toute les infos donc pas si compliqué, 
// rentrer dans la liste chainées des véhicules ( avec une boucle pour tous les faire)
// afficher les infos de la liste chainées, rentrer dans la liste chainées des victimes ( encore avec une boucle qui fait tout les chainons) et afficher les infos
// on aura : 
//
// " Stats pour "year" et "idée" ":
// véhicules n°? : purpose , victime n°? :type, genre,age,severity; victime n°?(...)...;
// véhicules n°? : purpose , (...);
// (...)
//
// on part du principe que purpose reste le meme par vehicule id, car on ne nous demande pas de l'afficher par victimes 

void afficher_crash(AVL *tete,char *n){
    tete->ida = 0;
    printf("%s",n);

    // recherche dans l'AVL/ABR car déjà equilibrer, en comparant ida
    // afficher les chainons vehicule 1 par 1,dans l'affichage d'un vehicule afficher les chainons victimes

}