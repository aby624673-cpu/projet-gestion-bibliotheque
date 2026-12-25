/* utils.c : saisies, affichage, comparateurs et numeros uniques */
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

/* Compteurs prives a ce fichier, sauvegardes dans les fichiers de donnees */
static int dernier_adherent = 0;
static int dernier_livre = 0;

/* Lit une ligne. Une ligne trop longue est videe et signalee par "trop long" */
int lire_ligne(char *dest, size_t taille)
{
    int c;
    size_t longueur = 0;
    int trop_long = 0;

    fflush(stdout);
    while ((c = getchar()) != EOF && c != '\n') {
        if (longueur + 1 < taille)
            dest[longueur++] = (char)c;
        else
            trop_long = 1;
    }
    /* retire le '\r' des fins de ligne Windows */
    if (longueur > 0 && dest[longueur - 1] == '\r')
        longueur--;
    dest[longueur] = '\0';

    if (c == EOF && longueur == 0)
        return 0;
    return trop_long ? -1 : 1;
}

/* Supprime les espaces au debut et a la fin */
static void rogner(char *s)
{
    size_t debut = strspn(s, " \t");
    size_t fin;

    memmove(s, s + debut, strlen(s + debut) + 1);
    fin = strlen(s);
    while (fin > 0 && (s[fin - 1] == ' ' || s[fin - 1] == '\t'))
        s[--fin] = '\0';
}

/* Redemande tant que le texte est vide ou trop long */
int saisir_texte(const char *invite, char *dest, size_t taille)
{
    int etat;

    for (;;) {
        printf("%s", invite);
        etat = lire_ligne(dest, taille);
        if (etat == 0)
            return 0;
        if (etat == 1) {
            rogner(dest);
            if (dest[0] != '\0')
                return 1;
        }
        printf("  Saisie invalide (1 a %d caracteres).\n", (int)taille - 1);
    }
}

/* Nom propre : lettres (accents compris), espaces, tirets, apostrophes */
static int est_nom_valide(const char *s)
{
    int lettres = 0;

    for (; *s != '\0'; s++) {
        unsigned char c = (unsigned char)*s;

        if (isalpha(c) || c >= 128)
            lettres++;
        else if (c != ' ' && c != '-' && c != '\'')
            return 0;
    }
    return lettres > 0;
}

int saisir_nom(const char *invite, char *dest, size_t taille)
{
    while (saisir_texte(invite, dest, taille)) {
        if (est_nom_valide(dest))
            return 1;
        printf("  Lettres, espaces, tirets et apostrophes uniquement.\n");
    }
    return 0;
}

/* Redemande tant que la saisie n'est pas un entier dans [min, max] */
int saisir_entier(const char *invite, int min, int max, int *valeur)
{
    char ligne[32];
    char *fin;
    long v;
    int etat;

    for (;;) {
        printf("%s", invite);
        etat = lire_ligne(ligne, sizeof ligne);
        if (etat == 0)
            return 0;
        errno = 0;
        v = strtol(ligne, &fin, 10);
        if (etat == 1 && fin != ligne && *fin == '\0' && errno == 0
            && v >= min && v <= max) {
            *valeur = (int)v;
            return 1;
        }
        printf("  Entrez un nombre entre %d et %d.\n", min, max);
    }
}

void afficher_adherent(const adherent_t *a)
{
    printf("N.%d | %s | %s, %05d %s | emprunts : %d\n",
           a->num, a->nom, a->adresse.rue, a->adresse.cp,
           a->adresse.ville, a->nb_emprunts);
}

void afficher_livre(const livre_t *l)
{
    printf("N.%d | %s | %s %s | ", l->num, l->titre,
           l->auteur.prenom, l->auteur.nom);
    if (l->emprunteur == DISPONIBLE)
        printf("disponible\n");
    else
        printf("emprunte par l'adherent N.%d\n", l->emprunteur);
}

/* Meme convention que strcmp : negatif, nul ou positif */
int comparer_texte(const char *a, const char *b)
{
    while (*a != '\0'
           && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* Vrai si "motif" apparait dans "texte" */
int contient(const char *texte, const char *motif)
{
    size_t i;

    for (; *texte != '\0'; texte++) {
        for (i = 0; motif[i] != '\0'; i++) {
            if (tolower((unsigned char)texte[i])
                != tolower((unsigned char)motif[i]))
                break;
        }
        if (motif[i] == '\0')
            return 1;
    }
    return 0;
}

int cmp_adherent_num(const void *a, const void *b)
{
    const adherent_t *x = a;
    const adherent_t *y = b;

    /* evite le depassement possible de x->num - y->num */
    return (x->num > y->num) - (x->num < y->num);
}

int cmp_livre_titre(const void *a, const void *b)
{
    const livre_t *x = a;
    const livre_t *y = b;
    int r = comparer_texte(x->titre, y->titre);

    /* a titre egal, on classe par numero */
    if (r != 0)
        return r;
    return (x->num > y->num) - (x->num < y->num);
}

int indice_adherent(const adherent_t *adhr, int n, int num)
{
    int i;

    for (i = 0; i < n; i++)
        if (adhr[i].num == num)
            return i;
    return -1;
}

int indice_livre(const livre_t *livres, int n, int num)
{
    int i;

    for (i = 0; i < n; i++)
        if (livres[i].num == num)
            return i;
    return -1;
}

int nouveau_num_adherent(void) { return ++dernier_adherent; }
int nouveau_num_livre(void)    { return ++dernier_livre; }
int dernier_num_adherent(void) { return dernier_adherent; }
int dernier_num_livre(void)    { return dernier_livre; }

void memoriser_num_adherent(int num)
{
    if (num > dernier_adherent)
        dernier_adherent = num;
}

void memoriser_num_livre(int num)
{
    if (num > dernier_livre)
        dernier_livre = num;
}
