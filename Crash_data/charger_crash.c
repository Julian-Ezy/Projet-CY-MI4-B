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

int minimum(int a, int b){
    if(a<b){
        return a;
    }
    return b;

}

int maximum(int a, int b){
    if(a>b){
        return a;

    }
    return b;

}

AVL *rotationGauche(AVL *a){
	AVL *pivot = a->fd;
    int eq_a=a->eq;
    int eq_p= pivot->eq;


	a->fd=pivot->fg;
	pivot->fg=a;
    a->eq = eq_a - maximum(eq_p,0) - 1;
    pivot->eq = minimum(eq_a - 2, minimum(eq_a + eq_p -2, eq_p - 1));
	return pivot;
} 



AVL *rotationDroite(AVL *a){
	AVL *pivot = a->fg;
    int eq_a=a->eq;
    int eq_p= pivot->eq;


	a->fg=pivot->fd;
	pivot->fd=a;
    a->eq = eq_a - minimum(eq_p,0) + 1;
    pivot->eq = maximum(eq_a + 2, maximum(eq_a + eq_p + 2, eq_p + 1));
	return pivot;
} 

AVL *doubleRotationDroite(AVL *a){
	a->fg=rotationGauche(a->fg);
	a=rotationDroite(a);
	return a;
}	

AVL *doubleRotationGauche(AVL *a){	
	a->fd=rotationDroite(a->fd);
	a=rotationGauche(a);
	return a;
}

AVL *equilibrage(AVL *a){
	if(a->eq ==2){
		if(a->fd->eq==-1){
			return doubleRotationGauche(a);
		}
		else{
			return rotationGauche(a);
		}
	}
	else if(a->eq ==-2){
		if(a->fg->eq==1){
			return doubleRotationDroite(a);
		}
		return rotationDroite(a);
	}
}						



