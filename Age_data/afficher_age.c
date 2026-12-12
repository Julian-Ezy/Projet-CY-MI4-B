#include "projet.h"

    int compter(Age *a,Parametre *t){ // t mis en pointeur pour mettre des -> comme pour l'utilisation des chainons pour pas mélanger
    int total = 0;
    int type_ok, genre_ok;

    for (int i = 0; i < NB_TYPES; i++) { 
        type_ok =  (i == 1 && (t->n2 == 1 || t->n2 == 3 || t->n2 == 5 || t->n2 == 7)) // combinaison pour lequels on a +1 donc conducteur
                || (i == 2 && (t->n2 == 2 || t->n2 == 3 || t->n2 == 6 || t->n2 == 7)) // combinaison pour lequels on a +2 donc passager
                || (i == 3 && (t->n2 == 4 || t->n2 == 5 || t->n2 == 6 || t->n2 == 7)); // combinaison pour lequels on a +4 donc pieton
        for (int j = 1; j < NB_GENRES; j++) {
            genre_ok = (t->n1 == 0) || (t->n1 == j); // si 0 alors tous donc le fait à chaque passage
            if (type_ok && genre_ok) { // on combine le choix et le type choisis pour envoyer le total 
                // ( ex : si t->n2 = 7/tous et t->n1 = 2/femmme :
                // total = a->nb[1][] )
                total += a->nb[i][j];
            }
        }
    }
    if (t->n2 == 7) { // si tout les types
        for (int j = 0; j < NB_GENRES; j++) { // on part de j = 0 car pour l'ajout si t->n1 = 0 on doit avoir 1 fois nb[0][0]
            if (t->n1 == 0 || t->n1 == j) {
                total += a->nb[0][j]; // alors on ajoute au total le cas du non renseigné du type pour le genre choisis
            }
        }
    }
    if (t->n1 == 0) { // si tout les genres
        for (int i = 1; i < NB_TYPES; i++) { // le cas du [0][0] est déjà ajouter si on en a besoin dans la boucle d'avant donc int i = 1
            type_ok =  (i == 1 && (t->n2 == 1 || t->n2 == 3 || t->n2 == 5 || t->n2 == 7)) 
                    || (i == 2 && (t->n2 == 2 || t->n2 == 3 || t->n2 == 6 || t->n2 == 7)) 
                    || (i == 3 && (t->n2 == 4 || t->n2 == 5 || t->n2 == 6 || t->n2 == 7));
            if (type_ok) {
                total += a->nb[i][0]; // alors on ajoute au total le cas du non renseigné du genre pour le type choisis 
            }
        }
    }
    return total;
    }    

void afficher_age(Age *tete,Parametre *t,int noage){
    Age *a;
    char *nom_types[NB_TYPES]   = {"Autres", "Conducteurs", "Passagers", "Pietons"};
    char *nom_genres[NB_GENRES] = {"Autres", "Hommes", "Femmes"};
    int total = 0;      // nbr de personnes de tout les ages avec les paramètres choisis 
    int nbrage = 0;       // nbr de personnes de (t.n = 1 : 1 age, t.n = 2 : tout les ages) avec les paramètres choisis  
    int max = 0;        // max de personnes qu'un seul age peut avoir avec les paramètres choisis (choix d'age compris)
    int nb, l, k;       // nb = nbr de personnes d'un age avec les paramètres choisis  (nous sert à avoir "total" et "nbrage")
    double pourcent;

    //on calcule total, nbrage et le max 
    for(a = tete; a != NULL; a = a->suivant){
        nb = compter(a, t);
        total += nb;
        if(t->n == 2 || a->age == t->age){
            nbrage += nb;
            if(nb > max){
                max = nb;
            }
        }
    }

    // rappel des paramètres quand on affichage les stats
    if(t->n == 1){
        printf("  Age : %d\n", t->age);
    }
    else{
        printf("  Age : tous\n");
    }
    if(t->n1 == 0){
    printf("  Genre : tous\n");
    }
    else{
        printf("  Genre : %s\n", nom_genres[t->n1]);
    }

    printf("  Types : ");
    if(t->n2 == 0){
        printf("rien");
    }
    else{
        for(k = 1; k < NB_TYPES; k++){
            if ((k == 1 && (t->n2 == 1 || t->n2 == 3 || t->n2 == 5 || t->n2 == 7))
            ||  (k == 2 && (t->n2 == 2 || t->n2 == 3 || t->n2 == 6 || t->n2 == 7))
            ||  (k == 3 && (t->n2 == 4 || t->n2 == 5 || t->n2 == 6 || t->n2 == 7))) {
                printf("%s ", nom_types[k]);
            }
        }
    }

    if(nbrage == 0){
        printf("\n\n  Aucune donnée pour ces paramètres.\n");
        return;
    }

    // on refait la boucle pour parcourir la liste 
    printf("\n\n  Age  Nombre  Pourcentage\n");
    for(a = tete; a != NULL; a = a->suivant){
        nb = compter(a, t); 
        if((t->n == 1 && a->age != t->age) || nb == 0){ //si on a choix de 1 age et que l'age correspond pas ou que il n'y a personne pour cette age on passe à l'age suivant
            continue;
        }
        pourcent = 100.0 * nb / total;      // le nb mis en pourcentage par rapport au nombre total de personne séléctionner
        l = nb * 50 / max;       // le nb mis en pourcentage (qui sera le nmbr max de caractères pour le diagramme) par rapport au max de personne sur un age (pour faire le diagramme)
        if(l == 0){ // si nb nul on affiche 1 |
            l = 1;
        }
        printf("  %3d   %6d %2.2f %% ", a->age,nb, pourcent); // %3 et %6 servent à aligner les prints correctement, car il y a une sorte de diagramme qui doit etre aligné pour etre correct
        for(k = 0; k < l; k++){
            printf("|");
        }
        printf("\n");
    }

    printf("\n Population filtrée (tous ages) : %d personnes (100 %%).\n", total);
    printf(" Dans l'affichage ci-dessus : %d personnes (%.2f %%).\n", nbrage, 100.0 * nbrage / total); //.2 pour 2 chiffres après la virgule
    printf(" %d personnes ignorées : année de naissance non renseignée.\n", noage);
}