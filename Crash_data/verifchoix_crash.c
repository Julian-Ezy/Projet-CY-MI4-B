#include "projet.h"

void verifchoix_crash(AVL* tete,char *ida,int year, int id){
    if(tete == NULL){
        printf("Aucune donnée d'âge exploitable dans ce fichier.\n");
        return;
    }
    if(!rechercherChar(tete,ida)){
        fprintf(stderr, "Erreur : collision_id %d pour l'année %d n'existe pas\n", id, year);
        exit(1);
    }
    
    afficher_crash(tete,ida,id);
}