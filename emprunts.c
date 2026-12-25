/* emprunts.c : emprunter, rendre et lister */
#include <stdio.h>
#include "emprunts.h"
#include "menu.h"

static void emprunter(adherent_t *adhr, int n_adhr,
                      livre_t *livres, int n_livres)
{
    int num, l, a;

    if (!saisir_entier("Numero du livre : ", 1, 1000000000, &num))
        return;
    l = indice_livre(livres, n_livres, num);
    if (l < 0) {
        printf("Livre introuvable.\n");
        return;
    }
    if (livres[l].emprunteur != DISPONIBLE) {
        printf("Ce livre est deja emprunte.\n");
        return;
    }
    if (!saisir_entier("Numero de l'adherent : ", 1, 1000000000, &num))
        return;
    a = indice_adherent(adhr, n_adhr, num);
    if (a < 0) {
        printf("Adherent introuvable.\n");
        return;
    }
    /* mise a jour des deux tableaux */
    livres[l].emprunteur = adhr[a].num;
    adhr[a].nb_emprunts++;
    printf("Emprunt enregistre.\n");
}

static void rendre(adherent_t *adhr, int n_adhr,
                   livre_t *livres, int n_livres)
{
    int num, l, a;

    if (!saisir_entier("Numero du livre rendu : ", 1, 1000000000, &num))
        return;
    l = indice_livre(livres, n_livres, num);
    if (l < 0) {
        printf("Livre introuvable.\n");
        return;
    }
    if (livres[l].emprunteur == DISPONIBLE) {
        printf("Ce livre n'est pas emprunte.\n");
        return;
    }
    a = indice_adherent(adhr, n_adhr, livres[l].emprunteur);
    if (a >= 0 && adhr[a].nb_emprunts > 0)
        adhr[a].nb_emprunts--;
    livres[l].emprunteur = DISPONIBLE;
    printf("Retour enregistre.\n");
}

static void lister_empruntes(const livre_t *livres, int n_livres)
{
    int i, total = 0;

    for (i = 0; i < n_livres; i++) {
        if (livres[i].emprunteur != DISPONIBLE) {
            afficher_livre(&livres[i]);
            total++;
        }
    }
    if (total == 0)
        printf("Aucun livre emprunte.\n");
}

static void lister_emprunteurs(const adherent_t *adhr, int n_adhr)
{
    int i, total = 0;

    for (i = 0; i < n_adhr; i++) {
        if (adhr[i].nb_emprunts > 0) {
            afficher_adherent(&adhr[i]);
            total++;
        }
    }
    if (total == 0)
        printf("Aucun emprunteur.\n");
}

int verifier_emprunts(adherent_t *adhr, int n_adhr,
                      const livre_t *livres, int n_livres)
{
    int i, a;

    for (i = 0; i < n_adhr; i++)
        adhr[i].nb_emprunts = 0;
    for (i = 0; i < n_livres; i++) {
        if (livres[i].emprunteur == DISPONIBLE)
            continue;
        a = indice_adherent(adhr, n_adhr, livres[i].emprunteur);
        if (a < 0)
            return 0;
        adhr[a].nb_emprunts++;
    }
    return 1;
}

void gestion_emprunts(adherent_t *adhr, int n_adhr,
                      livre_t *livres, int n_livres)
{
    char choix;

    do {
        menu_emprunts();
        choix = lire_menu();
        switch (choix) {
        case '1': emprunter(adhr, n_adhr, livres, n_livres); break;
        case '2': lister_empruntes(livres, n_livres); break;
        case '3': rendre(adhr, n_adhr, livres, n_livres); break;
        case '4': lister_emprunteurs(adhr, n_adhr); break;
        default:  break;
        }
    } while (choix != '5');
}
