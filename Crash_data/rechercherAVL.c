#include "projet.h"

int rechercherChar(AVL *tete, char *userida){
    if (tete == NULL){
        return 0;
    }
    if (!strcmp(tete->ida,userida)){
        return 1;
    }
    if(strcmp(tete->ida,userida)>0){
        return rechercherChar(tete->fg,userida);
    }
    else{
        return rechercherChar(tete->fd,userida);
    }
}

AVL *rechercherNoeudChar(AVL *tete, char *userida){
    if (tete == NULL){
        return NULL;
    }
    if (!strcmp(tete->ida,userida)){
        return tete;
    }
    if(strcmp(tete->ida,userida)>0){
        return rechercherNoeudChar(tete->fg,userida);
    }
    else{
        return rechercherNoeudChar(tete->fd,userida);
    }
}