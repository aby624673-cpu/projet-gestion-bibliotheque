/* emprunts.h : emprunts et retours */
#ifndef EMPRUNTS_H
#define EMPRUNTS_H

#include "utils.h"

void gestion_emprunts(adherent_t *adhr, int n_adhr,
                      livre_t *livres, int n_livres);

/* Controle apres chargement : chaque emprunteur doit exister.
   Recalcule nb_emprunts. Retourne 0 si les fichiers sont incoherents. */
int verifier_emprunts(adherent_t *adhr, int n_adhr,
                      const livre_t *livres, int n_livres);

#endif /* EMPRUNTS_H */
