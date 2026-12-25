/* main.c : programme principal et menu principal */
#include <stdio.h>
#include <stdlib.h>
#include "adherents.h"
#include "emprunts.h"
#include "fichiers.h"
#include "livres.h"
#include "menu.h"

int main(void)
{
    /* tableaux de travail locaux (pas de variables globales) */
    adherent_t adherents[MAX_ADHR];
    livre_t livres[MAX_LIVRES];
    int n_adhr, n_livres;
    char nom_adherents[260], nom_livres[260];
    char choix;

    /* noms des fichiers saisis au lancement */
    if (!saisir_texte("Fichier des adherents : ", nom_adherents,
                      sizeof nom_adherents)
        || !saisir_texte("Fichier des livres : ", nom_livres,
                         sizeof nom_livres)
        || !ouvrir_fichiers(nom_livres, nom_adherents))
        return EXIT_FAILURE;

    n_adhr = charger_adherents(adherents);
    n_livres = charger_livres(livres);

    /* on quitte sans rien ecrire pour ne pas abimer les donnees */
    if (n_adhr < 0 || n_livres < 0
        || !verifier_emprunts(adherents, n_adhr, livres, n_livres)) {
        printf("Fichiers invalides ou incoherents : arret sans modification.\n");
        fermer_fichiers();
        return EXIT_FAILURE;
    }

    do {
        menu_principal();
        choix = lire_menu();
        switch (choix) {
        case '1':
            gestion_adherents(adherents, &n_adhr, livres, &n_livres);
            break;
        case '2':
            gestion_livres(livres, &n_livres);
            break;
        case '3':
            gestion_emprunts(adherents, n_adhr, livres, n_livres);
            break;
        default:
            break;
        }
    } while (choix != '4');

    fin_prog(adherents, n_adhr, livres, n_livres);
    return EXIT_SUCCESS;
}
