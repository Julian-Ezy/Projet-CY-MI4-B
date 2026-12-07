#ifndef PROJET_H
#define PROJET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20          /* 2005 à 2024 compris */

/* ===================== YEAR_DATA ===================== */

typedef struct {
    int ntot;   /* nombre d'accidents */
    int n1;     /* indemnes */
    int n2;     /* tués */
    int n3;     /* blessés graves */
    int n4;     /* blessés légers */
} Info;

void charger_stats(const char *fichier, Info tab[NB_ANNEES]);
void choix_utilisateur(const Info tab[NB_ANNEES]);
void afficher_stats(int annee, const Info *info);
void afficher_ligne(const char *nom, int valeur, int total);

/* ===================== AGE_DATA ====================== */

#define NB_TYPES  4      /* 0 = autre, 1 = conducteur, 2 = passager, 3 = piéton */
#define NB_GENRES 3      /* 0 = autre / non relevé, 1 = masculin, 2 = féminin   */
#define AGE_MAX_SAISIE 123

/* Un chaînon = un âge. nb[type][genre] = nombre de personnes de cet âge
   (les indices sont directement les valeurs user_type et gender du csv). */
typedef struct Age {
    int age;
    int nb[NB_TYPES][NB_GENRES];
    struct Age *suivant;
} Age;

/* Paramètres choisis par l'utilisateur */
typedef struct {
    int n;        /* 1 = un âge, 2 = tous les âges */
    int age;      /* l'âge choisi (si n == 1) */
    int n1;       /* genre : 0 = tous, 1 = hommes, 2 = femmes */
    int n2;       /* types : 1 = conducteurs + 2 = passagers + 4 = piétons (0 = tous) */
} Parametre;

/* saisie.c */
int lire_entier(int *n);

/* liste_age.c */
Age *chercher_age(Age **tete, int age);
void liberer_ages(Age *tete);

/* charger_ages.c */
Age *charger_ages(const char *fichier, int *inconnus);

/* parametre_menu.c */
Parametre parametre_menu(void);

/* choix_age.c */
void choix_age(const Age *tete, int inconnus);

/* afficher_ages.c */
void afficher_ages(const Age *tete, const Parametre *t, int inconnus);

#endif