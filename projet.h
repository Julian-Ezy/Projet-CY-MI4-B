#ifndef PROJET_H
#define PROJET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20          

// YEAR_DATA 

typedef struct {
    int ntot;   // nombre d'accidents 
    int n1;     // indemnes 
    int n2;     // tués 
    int n3;     // blessés graves 
    int n4;     // blessés légers 
} Info;

void charger_stats(char *fichier, Info tab[NB_ANNEES]);
void choix_utilisateur(Info tab[NB_ANNEES]);
void afficher_stats(int annee,Info *info);
void afficher_ligne(char *nom, int valeur, int total);

// AGE_DATA 

#define NB_TYPES  4      // 0 = autre, 1 = conducteur, 2 = passager, 3 = piéton 
#define NB_GENRES 3      // 0 = non renseigné, 1 = masculin, 2 = féminin   
#define AGE_MAX 123

// Un chaînon = un age.nb[type][genre] = nombre de personnes de cet age (les indices sont directement les valeurs user_type et gender du csv)
typedef struct Age {
    int age;
    int nb[NB_TYPES][NB_GENRES];
    struct Age *suivant;
}Age;

// Paramètres choisis par l'utilisateur 
typedef struct {
    int n;        // 1 = un âge, 2 = tous les âges 
    int age;      // l'âge choisi (si n = 1) 
    int n1;       // genre : 0 = tous, 1 = hommes, 2 = femmes 
    int n2;       // types : +1 = conducteurs ,+ 2 = passagers ,+ 4 = piétons (7 = tous) (0 = rien donc on fait pas la suite du programme)
                  // en faisant des additions avec +1 +2 ou +4, on a à chaque fois une combinaison différente entre 1 et 7, qui représentera 1 des 7 possibilitées
} Parametre;


Age *chercher_age(Age **tete, int age);
void liberer_age(Age *tete);
Age *charger_age(char *fichier, int *noage);
Parametre parametre_menu();
void choix_age(Age *tete, int noage);
void afficher_age(Age *tete,Parametre *t, int noage);

// CRASH_DATA





typedef struct Victime{
    int n; // numero de la victime
    int type; 
    int genre; 
    int age;
    int severity; 
    struct Victime *suivant;
}Victime;

typedef struct Vehicule{
    int idv; // numero de la voiture (id tout simplement)
    int purpose; // raison du déplacement
    Victime *Vi; // liste chainée des victimes
    struct Vehicule *suivant;
}Vehicule;

typedef struct AVL{
    char ida[13]; // id (annee + id accident) (mis en char parce que trop long pour un int et en plus quand on le récupère c'est déjà un char)
    Vehicule *Ve; // liste chainée des véhicules
    struct AVL *fg;
    struct AVL *fd;
    int eq; // équilibre
}AVL;

AVL *charger_crash(char *fichier);
void choix_crash(AVL *tete);
void verifchoix_crash(AVL* tete,char *ida,int year, int id);
void afficher_crash(AVL *tete,char *ida,int id);
int rechercherChar(AVL *tete, char *userida);
AVL *rechercherNoeudChar(AVL *tete, char *userida);
AVL *creationArbre(char *id);
AVL *insertionAVL(AVL *a, char *id, int *h);
int minimum(int a, int b);
int maximum(int a, int b);
AVL *rotationGauche(AVL *a);
AVL *rotationDroite(AVL *a);
AVL *doubleRotationGauche(AVL *a);
AVL *doubleRotationDroite(AVL *a);
AVL *equilibrage(AVL *a);
Vehicule *chercher_vehicule(Vehicule **tete, int idv, int purpose);
Victime *chercher_victime(Victime **tete, int type,int genre,int age, int severity);
void liberer_victimes(Victime *tete);
void liberer_vehicules(Vehicule *tete);
void liberer_AVL(AVL *tete);

#endif