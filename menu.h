/* menu.h : affichage des menus et lecture du choix */
#ifndef MENU_H
#define MENU_H

void menu_principal(void);
void menu_adherents(void);
void menu_livres(void);
void menu_emprunts(void);

/* Lit un choix valide pour le dernier menu affiche.
   Si l'entree est fermee, retourne l'option de retour / quitter. */
char lire_menu(void);

#endif /* MENU_H */
