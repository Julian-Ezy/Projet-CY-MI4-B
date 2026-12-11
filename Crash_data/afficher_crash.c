#include "projet.h"

char *ntype(int type){
    if (type == 1){
      return "Conducteur";
    }
    if (type == 2){
      return "Passager";
    }
    if (type == 3){
      return "Pieton";
    }
    if (type == 0){ 
      return "Non renseigne";
    }
  return "Inconnu";
}
char *nseverity(int severity){
    if (severity == 1){
      return "Indemne";
    }
    if (severity == 2){
      return "Tue";
    }
    if (severity == 3){
      return "Blesse grave";
    }
    if (severity == 4){
      return "Blesse leger";
    }
    if (severity == 0){
      return "Non renseigne";
    }
  return "Inconnu";
}
char *ngender(int gender){
    if (gender == 1){
      return "Masculin";
    }
    if (gender == 2){
      return "Feminin";
    }
    if (gender == 0){
      return "Non renseigne";
    }
  return "Inconnu";
}
char *npurpose(int purpose){
    if (purpose == 1){
      return "Domicile-travail";
    }
    if (purpose == 2){
      return "Domicile-ecole";
    }
    if (purpose == 3){
      return "Courses";
    }
    if (purpose == 4){
      return "Deplacement professionnel";
    }
    if (purpose == 5){
      return "Loisirs";
    }
    if (purpose == 0){
      return "Non renseigne";
    }
  return "Inconnu";
}

void afficher_crash(AVL *tete, char *n,int id){
  AVL *accident = rechercherNoeudChar(tete, n);

  if (accident == NULL){
    fprintf(stderr, "Erreur : collision_id %s n'existe pas\n", n);
    exit(1);
  }

  // Affichage de l'année et de l'identifiant
  printf("\n");
  printf("==============================================\n");
  printf("          STATISTIQUES DE L'ACCIDENT          \n");
  printf("==============================================\n");
  printf(" Annee : %.*s\n", 4, n);
  printf(" ID accident : %d\n", id);
  printf("----------------------------------------------\n");

  Vehicule *vehicule = accident->Ve;

  if (vehicule == NULL){
    printf("\n  Aucun vehicule enregistre pour cet accident.\n");
  }

  int nbve= 0;
  int nbvi = 0;

  while (vehicule != NULL) {

    nbve++;

    printf("\n------------------------------------------------\n");
    printf(" Vehicule n°%d\n",vehicule->idv);
    printf(" Purpose : %s\n", npurpose(vehicule->purpose));
    printf("------------------------------------------------\n");

    Victime *victime = vehicule->Vi;

    if (victime == NULL) {
      printf("      Aucune victime enregistree.\n");
    }

    while (victime != NULL) {

    nbvi++;
    
    printf("\n      Victime n°%d\n", victime->n);
    printf("- Type     : %s\n", ntype(victime->type));
    printf("- Genre    : %s\n", ngender(victime->genre));
    if (victime->age == -1){
      printf("- Age      : Non renseigne\n");
    }
    else{
      printf("- Age      : %d\n", victime->age);
    }
    printf("- Severite : %s\n", nseverity(victime->severity));

    victime = victime->suivant;
    }

    vehicule = vehicule->suivant;
  }

  printf("\n==================================================\n");
  printf("  TOTAL : %d vehicule(s) | %d victime(s)\n",nbve, nbvi);
  printf("==================================================\n\n");
}