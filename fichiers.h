/* fichiers.h : chargement et sauvegarde */
#ifndef FICHIERS_H
#define FICHIERS_H

#include <stdio.h>
#include "utils.h"

/* Variables globales demandees par le sujet (definies dans fichiers.c) */
extern FILE *f_adherents;
extern FILE *f_livres;

/* Retourne 1 si les deux fichiers sont ouverts, 0 sinon */
int ouvrir_fichiers(const char *nom_livres, const char *nom_adherents);
void fermer_fichiers(void);

/* Retournent le nombre d'elements lus, ou -1 si le fichier est invalide */
int charger_adherents(adherent_t *adherents);
int charger_livres(livre_t *livres);

/* Sauvegarde les deux tableaux puis ferme les fichiers */
void fin_prog(adherent_t *adhr, int n_adhr, livre_t *livres, int n_livres);

#endif /* FICHIERS_H */
