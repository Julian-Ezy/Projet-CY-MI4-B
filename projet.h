#ifndef PROJET_H
#define PROJET_H

#include <stdio.h>
#include <stdlib.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20          /* 2005 à 2024 compris */

/* Statistiques d'une année */
typedef struct {
    int ntot;   /* nombre d'accidents */
    int n1;     /* indemnes */
    int n2;     /* tués */
    int n3;     /* blessés graves */
    int n4;     /* blessés légers */
    int n0;     /* gravité non renseignée (0 dans le csv) */
} Info;

/* stat.c */
void charger_stats(const char *fichier, Info tab[NB_ANNEES]);

/* choix_utilisateur.c */
int lire_entier(void);
void choix_utilisateur(const Info tab[NB_ANNEES]);

#endif