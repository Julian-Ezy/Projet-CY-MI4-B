#include "projet.h"

void afficher_ligne(const char *nom, int valeur, int total){
    double pourcent = 0;

    if(total > 0){
        pourcent = 100.0 * valeur / total;
    }
    printf("  %-16s : %8d  (%5.2f %%)\n", nom, valeur, pourcent);
}