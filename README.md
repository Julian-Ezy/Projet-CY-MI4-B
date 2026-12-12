# S1-Projet-Info-PreIng2 Mi-4B

Utiliser la commande make dans le terminal pour compiler et crée l'exécutable crashTech.
make clean  pour supprimer l'exécutable
make re     pour nettoyer puis recompile

Exécution :

Le programme demande trois arguments : l'exécutable, le mode, puis le fichier de données.
EX :
./crashTech YEAR_DATA  cy_crash_tech_big_shuffled.csv
./crashTech AGE_DATA   cy_crash_tech_big_shuffled.csv
./crashTech CRASH_DATA cy_crash_tech_big_shuffled.csv
Si les arguments sont faux, le fichier est introuvable ou mal formé, le programme s'arrête avec un message d'erreur explicite.

YEAR_DATA

Tapez une année entre 2005 et 2024 (ou 0 pour quitter).
Le programme affiche le nombre d'accidents de l'année et le nombre de victimes par gravité : indemnes, tués, blessés graves, blessés légers (avec les pourcentages).

AGE_DATA

Le programme pose des paramètres (en tapant le nombre indiqué), puis demande une confirmation :

Paramètre 1 (âge): 1 pour un âge précis (puis tapez l'âge, entre 0 et 123), 2 pour tous les âges.
Paramètre 2 (genre) : 0 tout le monde, 1 hommes, 2 femmes.
Paramètre 3 (types de personnes) : trois questions (conducteurs, passagers, piétons), répondre 1 pour oui et 0 pour non. 

Confirmation : 1 si les paramètres conviennent, 0 pour tout recommencer.

Le programme affiche une ligne par âge, avec le nombre de victime, leur paramètre (pourcentage) et la pyramide des âges. 
EX :
  Age  | Pourcentage
    0  |   0.13 % ||
    1  |   0.21 % ||||
    2  |   0.50 % |||||||||

CRASH_DATA

La creation de l'AVL prend quelques secondes (environ 7 s).
Tapez l'année (2005 à 2024), puis le numéro de l'accident (collision_id, par exemple 1).
Le programme affiche tous les véhicules de l'accident avec leur type de trajet, et pour chacun ses victimes (type, genre, âge, gravité).
Si aucun accident ne correspond, le programme l'indique.
