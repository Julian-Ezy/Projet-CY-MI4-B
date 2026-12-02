#ifndef PROJET_H
#define PROJET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20          // 2005 à 2024 compris 

// Statistiques d'une année 
typedef struct {
    int ntot;   // nombre d'accidents 
    int n1;     // indemnes 
    int n2;     // tués 
    int n3;     // blessés graves 
    int n4;     // blessés légers 
} Info;


void charger_stats(const char *fichier, Info tab[NB_ANNEES]);
void choix_utilisateur(const Info tab[NB_ANNEES]);
void afficher_stats(int annee, const Info *info);
void afficher_ligne(const char *nom, int valeur, int total);

typedef struct {
int n;  // choix age
int age;  // age ou tranche d'age
int n1;  // choix du genre (combinaison)
int n2;  // choix du type (combinaison)
}Parametre;

typedef struct chainonAge {
    int age;
    int total_count;

    // Combinaisons utiles pour les filtres croises
    int homme_conducteur, homme_passager, homme_pieton, homme_autretype;
    int femme_conducteur, femme_passager, femme_pieton, femme_autretype;
    int autregenre_conducteur, autregenre_passager, autregenre_pieton, autregenre_autretype;

    struct chainonAge *pnext;
}ChainonAge;

#endif