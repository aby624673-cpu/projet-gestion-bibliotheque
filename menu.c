/* menu.c : affichage et navigation des menus */
#include <stdio.h>
#include "menu.h"
#include "utils.h"

/* Plus grand choix accepte par le menu affiche */
static char choix_max = '4';

void menu_principal(void)
{
    printf("\n===== BIBLIOTHEQUE ISEP DIAMNIADIO =====\n"
           "1- Gestion des adherents\n"
           "2- Gestion des livres\n"
           "3- Gestion des emprunts\n"
           "4- Quitter\n");
    choix_max = '4';
}

void menu_adherents(void)
{
    printf("\n----- Gestion des adherents -----\n"
           "1- Ajouter\n2- Modifier\n3- Supprimer\n"
           "4- Liste triee par numero\n5- Rechercher par nom\n"
           "6- Retour au menu principal\n");
    choix_max = '6';
}

void menu_livres(void)
{
    printf("\n----- Gestion des livres -----\n"
           "1- Ajouter\n2- Modifier\n3- Supprimer\n"
           "4- Liste triee par titre\n5- Rechercher par titre\n"
           "6- Retour au menu principal\n");
    choix_max = '6';
}

void menu_emprunts(void)
{
    printf("\n----- Gestion des emprunts -----\n"
           "1- Emprunter un livre\n2- Livres empruntes\n"
           "3- Rendre un livre\n4- Liste des emprunteurs\n"
           "5- Retour au menu principal\n");
    choix_max = '5';
}

char lire_menu(void)
{
    char ligne[16];
    int etat;

    for (;;) {
        printf("Votre choix : ");
        etat = lire_ligne(ligne, sizeof ligne);
        if (etat == 0)
            return choix_max;
        if (etat == 1 && ligne[0] >= '1' && ligne[0] <= choix_max
            && ligne[1] == '\0')
            return ligne[0];
        /* '\a' : signal sonore */
        printf("\aChoix invalide.\n");
    }
}
