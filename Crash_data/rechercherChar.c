#include "projet.h"

int rechercherChar(AVL *tete, char *userida){
    if (tete == NULL){
        return 0;
    }
    if (!strmcp(tete->ida,userida)){
        return 1;
    }
    if(strmcp(tete->ida,userida)<0){
        return rechercherChar(tete->fg,userida);
    }
    else{
        return rechercherChar(tete->fd,userida);
    }
}