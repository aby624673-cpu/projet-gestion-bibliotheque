/* livres.c : ajout, modification, suppression, tri et recherche */
#include <stdio.h>
#include <stdlib.h>
#include "livres.h"
#include "menu.h"

/* Saisit le titre et l'auteur. Retourne 0 si la saisie est interrompue */
static int saisir_livre(livre_t *l)
{
    return saisir_texte("Titre : ", l->titre, TAILLE)
        && saisir_nom("Nom de l'auteur : ", l->auteur.nom, TAILLE)
        && saisir_nom("Prenom de l'auteur : ", l->auteur.prenom, TAILLE);
}

/* Demande un numero et retourne l'indice correspondant, ou -1 */
static int choisir_livre(const livre_t *livres, int n)
{
    int num, i;

    if (!saisir_entier("Numero du livre : ", 1, 1000000000, &num))
        return -1;
    i = indice_livre(livres, n, num);
    if (i < 0)
        printf("Livre introuvable.\n");
    return i;
}

static void ajouter_livre(livre_t *livres, int *n)
{
    livre_t l = {0};

    if (*n >= MAX_LIVRES) {
        printf("Capacite maximale atteinte (%d).\n", MAX_LIVRES);
        return;
    }
    if (!saisir_livre(&l))
        return;
    l.num = nouveau_num_livre();
    l.emprunteur = DISPONIBLE;
    livres[*n] = l;
    (*n)++;
    printf("Livre ajoute avec le numero %d.\n", l.num);
}

static void modifier_livre(livre_t *livres, int n)
{
    int i = choisir_livre(livres, n);
    livre_t copie;

    if (i < 0)
        return;
    afficher_livre(&livres[i]);
    copie = livres[i];
    if (saisir_livre(&copie)) {
        livres[i] = copie;
        printf("Livre modifie.\n");
    }
}

static void supprimer_livre(livre_t *livres, int *n)
{
    int i = choisir_livre(livres, *n);
    int j;

    if (i < 0)
        return;
    if (livres[i].emprunteur != DISPONIBLE) {
        printf("Suppression impossible : livre emprunte.\n");
        return;
    }
    /* decalage vers l'avant pour ne laisser aucun trou */
    for (j = i; j < *n - 1; j++)
        livres[j] = livres[j + 1];
    (*n)--;
    printf("Livre supprime.\n");
}

static void lister_livres(livre_t *livres, int n)
{
    int i;

    if (n == 0) {
        printf("Aucun livre.\n");
        return;
    }
    qsort(livres, (size_t)n, sizeof livres[0], cmp_livre_titre);
    for (i = 0; i < n; i++)
        afficher_livre(&livres[i]);
}

static void rechercher_livre(const livre_t *livres, int n)
{
    char titre[TAILLE];
    int i, trouves = 0;

    if (!saisir_texte("Titre recherche : ", titre, TAILLE))
        return;
    for (i = 0; i < n; i++) {
        if (contient(livres[i].titre, titre)) {
            afficher_livre(&livres[i]);
            trouves++;
        }
    }
    if (trouves == 0)
        printf("Aucun livre trouve.\n");
}

void gestion_livres(livre_t *livres, int *n_livres)
{
    char choix;

    do {
        menu_livres();
        choix = lire_menu();
        switch (choix) {
        case '1': ajouter_livre(livres, n_livres); break;
        case '2': modifier_livre(livres, *n_livres); break;
        case '3': supprimer_livre(livres, n_livres); break;
        case '4': lister_livres(livres, *n_livres); break;
        case '5': rechercher_livre(livres, *n_livres); break;
        default:  break;
        }
    } while (choix != '6');
}
