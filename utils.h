/* utils.h : types partages et fonctions utilitaires */
#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

#define MAX_ADHR    100   /* capacite du tableau des adherents */
#define MAX_LIVRES  200   /* capacite du tableau des livres    */
#define TAILLE      50    /* taille des chaines de caracteres  */
#define DISPONIBLE  (-1)  /* livre non emprunte                */

typedef struct {
    int  cp;
    char ville[TAILLE];
    char rue[TAILLE];
} adresse_t;

typedef struct {
    int       num;
    char      nom[TAILLE];
    adresse_t adresse;
    int       nb_emprunts;
} adherent_t;

typedef struct {
    char nom[TAILLE];
    char prenom[TAILLE];
} auteur_t;

typedef struct {
    int      num;
    char     titre[TAILLE];
    auteur_t auteur;
    int      emprunteur;   /* -1 si le livre est disponible */
} livre_t;

/* Saisies securisees : retournent 0 si l'entree est fermee (EOF) */
int lire_ligne(char *dest, size_t taille);
int saisir_texte(const char *invite, char *dest, size_t taille);
int saisir_nom(const char *invite, char *dest, size_t taille);
int saisir_entier(const char *invite, int min, int max, int *valeur);

/* Affichage d'un enregistrement */
void afficher_adherent(const adherent_t *a);
void afficher_livre(const livre_t *l);

/* Comparaisons sans tenir compte des majuscules */
int comparer_texte(const char *a, const char *b);
int contient(const char *texte, const char *motif);

/* Comparateurs pour qsort() */
int cmp_adherent_num(const void *a, const void *b);
int cmp_livre_titre(const void *a, const void *b);

/* Recherche par numero : retourne l'indice ou -1 */
int indice_adherent(const adherent_t *adhr, int n, int num);
int indice_livre(const livre_t *livres, int n, int num);

/* Numeros uniques : un numero n'est jamais reattribue */
int  nouveau_num_adherent(void);
int  nouveau_num_livre(void);
int  dernier_num_adherent(void);
int  dernier_num_livre(void);
void memoriser_num_adherent(int num);
void memoriser_num_livre(int num);

#endif /* UTILS_H */
