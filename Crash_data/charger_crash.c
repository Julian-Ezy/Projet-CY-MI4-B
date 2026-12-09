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
    AVL *chainon;
    char ligne[256];
    char n[13];
    int annee, type, genre, naissance, age, severity, purpose, id, idv;
    int verif;
    int numero = 1;               // numéro de la ligne lue
    int *noage;
    *noage = 0;

    if(f == NULL){
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier '%s'.\n", fichier);
        exit(1);
    }

    // vérif de l'en-tête
    if(fgets(ligne, sizeof(ligne), f) == NULL || strncmp(ligne, "year;", 5) != 0){
        fprintf(stderr, "Erreur : fichier vide ou en-tête invalide.\n");
        exit(1);
    }

    while(fgets(ligne, sizeof(ligne), f) != NULL){
        numero++;
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;             
        }

        verif = sscanf(ligne, "%d;%d;%d;%*[^;];%d;%d;%d;%d;%d;",&annee, &id, &idv, &type, &severity, &genre, &naissance, &purpose);
        if(verif != 8){
            fprintf(stderr, "Erreur : ligne %d invalide.\n", numero);
            exit(1);
        }
        if(annee < ANNEE_MIN || annee > ANNEE_MAX){
            fprintf(stderr, "Erreur : ligne %d, année %d hors de %d-%d.\n", numero, annee, ANNEE_MIN, ANNEE_MAX);
            exit(1);
        }
        if(id < 0 || id > 99999999){
            fprintf(stderr, "Erreur : ligne %d, accident %d n'est pas valide\n", numero, id);
            exit(1);
        }
        if(idv < 0 || idv > 30 ){
            fprintf(stderr, "Erreur : ligne %d, id du vehicule %d n'est pas valide\n", numero, idv);
            exit(1);
        }
        // valeurs inattendues : rangées dans la case 0 ("autre")
        if(type < 1 || type > 3){
            type = 0;
            fprintf(stderr, "Erreur : ligne %d, le type %d n'est pas valide\n", numero, type);
        }
        if(severity < 1|| severity > 4){
            fprintf(stderr, "Erreur : ligne %d, severity %d n'est pas valide\n",numero, severity);
            exit(1);
        }
        // valeurs inattendues : rangées dans la case 0 ("autre")
        if(genre < 1 || genre > 2){
            genre = 0;
            fprintf(stderr, "Erreur : ligne %d, le genre %d n'est pas valide\n", numero, genre);
        }
        // année de naissance non renseignée
        if(naissance == 0){
            (*noage)++;
            continue;
        }

        age = annee - naissance;  // age au moment de l'accident
        if(naissance < 0 || age < 0){
            fprintf(stderr, "Erreur : ligne %d, année de naissance %d invalide.\n", numero, naissance);
            exit(1);
        }
        if( purpose < -1 || purpose > 9){
            fprintf(stderr, "Erreur : ligne %d, le type de trajet %d n'est pas valide\n", numero, purpose);
            exit(1);
        }


        sprintf(n,"%d%08d", annee, id);

        AVL insertionAVL(Arbre a, Element e, int *h)
        {
            if(a == NULL)
            {
                *h = 1;
                return creationArbre(e);
            }
            if(e < element(a))              // rajouter s'il existe
            {
                a->fg = insertionAVL(fg(a), e, h);
                *h = -(*h);
            }
            else if(e > element(a))
            {
                a->fd = insertionAVL(fd(a), e, h);
            }
            else
            {
                *h = 0;
                return a;
            }
            if(*h != 0)
            {
                a->eq = a->eq) + *h;
                a = equilibrageAVL(a);
                if(a->eq) == 0)
                {
                    *h = 0;
                }
                else
                {
                    *h = 1;
                }
            }
            return a;

        }


    fclose(f);
    return tete;
}

