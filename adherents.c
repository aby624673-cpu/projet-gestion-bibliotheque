/* adherents.c : ajout, modification, suppression, tri et recherche */
#include <stdio.h>
#include <stdlib.h>
#include "adherents.h"
#include "menu.h"

/* Saisit le nom et l'adresse. Retourne 0 si la saisie est interrompue */
static int saisir_adherent(adherent_t *a)
{
    return saisir_nom("Nom : ", a->nom, TAILLE)
        && saisir_entier("Code postal : ", 0, 99999, &a->adresse.cp)
        && saisir_nom("Ville : ", a->adresse.ville, TAILLE)
        && saisir_texte("Rue : ", a->adresse.rue, TAILLE);
}

/* Demande un numero et retourne l'indice correspondant, ou -1 */
static int choisir_adherent(const adherent_t *adhr, int n)
{
    int num, i;

    if (!saisir_entier("Numero de l'adherent : ", 1, 1000000000, &num))
        return -1;
    i = indice_adherent(adhr, n, num);
    if (i < 0)
        printf("Adherent introuvable.\n");
    return i;
}

static void ajouter_adherent(adherent_t *adhr, int *n)
{
    adherent_t a = {0};

    if (*n >= MAX_ADHR) {
        printf("Capacite maximale atteinte (%d).\n", MAX_ADHR);
        return;
    }
    if (!saisir_adherent(&a))
        return;
    /* le numero n'est attribue qu'apres une saisie complete */
    a.num = nouveau_num_adherent();
    adhr[*n] = a;
    (*n)++;
    printf("Adherent ajoute avec le numero %d.\n", a.num);
}

static void modifier_adherent(adherent_t *adhr, int n)
{
    int i = choisir_adherent(adhr, n);
    adherent_t copie;

    if (i < 0)
        return;
    afficher_adherent(&adhr[i]);
    /* on travaille sur une copie : numero et emprunts sont conserves */
    copie = adhr[i];
    if (saisir_adherent(&copie)) {
        adhr[i] = copie;
        printf("Adherent modifie.\n");
    }
}

static void supprimer_adherent(adherent_t *adhr, int *n,
                               const livre_t *livres, int n_livres)
{
    int i = choisir_adherent(adhr, *n);
    int j;

    if (i < 0)
        return;
    /* interdit de supprimer un adherent qui detient un livre */
    for (j = 0; j < n_livres; j++) {
        if (livres[j].emprunteur == adhr[i].num) {
            printf("Suppression impossible : livres non rendus.\n");
            return;
        }
    }
    /* decalage vers l'avant pour ne laisser aucun trou */
    for (j = i; j < *n - 1; j++)
        adhr[j] = adhr[j + 1];
    (*n)--;
    printf("Adherent supprime.\n");
}

static void lister_adherents(adherent_t *adhr, int n)
{
    int i;

    if (n == 0) {
        printf("Aucun adherent.\n");
        return;
    }
    qsort(adhr, (size_t)n, sizeof adhr[0], cmp_adherent_num);
    for (i = 0; i < n; i++)
        afficher_adherent(&adhr[i]);
}

/* Recherche sur tout ou partie du nom, sans tenir compte de la casse */
static void rechercher_adherent(const adherent_t *adhr, int n)
{
    char nom[TAILLE];
    int i, trouves = 0;

    if (!saisir_texte("Nom recherche : ", nom, TAILLE))
        return;
    for (i = 0; i < n; i++) {
        if (contient(adhr[i].nom, nom)) {
            afficher_adherent(&adhr[i]);
            trouves++;
        }
    }
    if (trouves == 0)
        printf("Aucun adherent trouve.\n");
}

void gestion_adherents(adherent_t *adhr, int *n_adhr,
                       livre_t *livres, int *n_livres)
{
    char choix;

    do {
        menu_adherents();
        choix = lire_menu();
        switch (choix) {
        case '1': ajouter_adherent(adhr, n_adhr); break;
        case '2': modifier_adherent(adhr, *n_adhr); break;
        case '3': supprimer_adherent(adhr, n_adhr, livres, *n_livres); break;
        case '4': lister_adherents(adhr, *n_adhr); break;
        case '5': rechercher_adherent(adhr, *n_adhr); break;
        default:  break;
        }
    } while (choix != '6');
}
