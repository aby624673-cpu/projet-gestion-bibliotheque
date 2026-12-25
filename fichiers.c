/* fichiers.c : persistance dans deux fichiers binaires.
   Format : signature (4 octets), dernier numero, nombre, enregistrements */
#include <errno.h>
#include <string.h>
#include "fichiers.h"

#define SIG_ADHERENTS "ADH1"
#define SIG_LIVRES    "LIV1"
#define TAILLE_NOM    260

FILE *f_adherents = NULL;
FILE *f_livres = NULL;

/* Noms memorises pour reecrire les fichiers a la sortie */
static char chemin_adherents[TAILLE_NOM];
static char chemin_livres[TAILLE_NOM];

/* Ouvre en lecture ; cree le fichier seulement s'il n'existe pas */
static FILE *ouvrir_un(const char *nom)
{
    FILE *f = fopen(nom, "r+b");

    if (f == NULL && errno == ENOENT) {
        f = fopen(nom, "w+b");
        if (f != NULL)
            printf("Nouveau fichier cree : %s\n", nom);
    }
    if (f == NULL)
        perror(nom);
    return f;
}

int ouvrir_fichiers(const char *nom_livres, const char *nom_adherents)
{
    if (strcmp(nom_livres, nom_adherents) == 0) {
        printf("Les deux fichiers doivent etre differents.\n");
        return 0;
    }
    if (strlen(nom_livres) >= TAILLE_NOM
        || strlen(nom_adherents) >= TAILLE_NOM)
        return 0;
    strcpy(chemin_livres, nom_livres);
    strcpy(chemin_adherents, nom_adherents);

    f_livres = ouvrir_un(chemin_livres);
    f_adherents = ouvrir_un(chemin_adherents);
    if (f_livres == NULL || f_adherents == NULL) {
        fermer_fichiers();
        return 0;
    }
    return 1;
}

void fermer_fichiers(void)
{
    if (f_livres != NULL)
        fclose(f_livres);
    if (f_adherents != NULL)
        fclose(f_adherents);
    f_livres = NULL;
    f_adherents = NULL;
}

/* Lit un tableau complet. Un fichier vide contient 0 element */
static int charger(FILE *f, const char *signature, void *tab,
                   size_t taille, int max, int *dernier)
{
    char sig[4];
    int n;
    size_t lus;

    *dernier = 0;
    rewind(f);
    lus = fread(sig, 1, sizeof sig, f);
    if (lus == 0 && feof(f))
        return 0;
    if (lus != sizeof sig || memcmp(sig, signature, sizeof sig) != 0
        || fread(dernier, sizeof *dernier, 1, f) != 1
        || fread(&n, sizeof n, 1, f) != 1
        || n < 0 || n > max
        || fread(tab, taille, (size_t)n, f) != (size_t)n)
        return -1;
    return n;
}

int charger_adherents(adherent_t *adherents)
{
    int dernier, i;
    int n = charger(f_adherents, SIG_ADHERENTS, adherents,
                    sizeof adherents[0], MAX_ADHR, &dernier);

    if (n < 0)
        return -1;
    memoriser_num_adherent(dernier);
    for (i = 0; i < n; i++)
        memoriser_num_adherent(adherents[i].num);
    return n;
}

int charger_livres(livre_t *livres)
{
    int dernier, i;
    int n = charger(f_livres, SIG_LIVRES, livres,
                    sizeof livres[0], MAX_LIVRES, &dernier);

    if (n < 0)
        return -1;
    memoriser_num_livre(dernier);
    for (i = 0; i < n; i++)
        memoriser_num_livre(livres[i].num);
    return n;
}

/* Vide puis reecrit un fichier. Retourne 1 si tout est ecrit */
static int sauvegarder(FILE **f, const char *nom, const char *signature,
                       const void *tab, size_t taille, int n, int dernier)
{
    int ok;

    *f = freopen(nom, "wb", *f);
    if (*f == NULL)
        return 0;
    ok = fwrite(signature, 1, 4, *f) == 4
        && fwrite(&dernier, sizeof dernier, 1, *f) == 1
        && fwrite(&n, sizeof n, 1, *f) == 1
        && fwrite(tab, taille, (size_t)n, *f) == (size_t)n;
    if (fclose(*f) != 0)
        ok = 0;
    *f = NULL;
    return ok;
}

void fin_prog(adherent_t *adhr, int n_adhr, livre_t *livres, int n_livres)
{
    int ok_a = sauvegarder(&f_adherents, chemin_adherents, SIG_ADHERENTS,
                           adhr, sizeof adhr[0], n_adhr,
                           dernier_num_adherent());
    int ok_l = sauvegarder(&f_livres, chemin_livres, SIG_LIVRES,
                           livres, sizeof livres[0], n_livres,
                           dernier_num_livre());

    fermer_fichiers();
    if (ok_a && ok_l)
        printf("\nDonnees sauvegardees avec succes.\n"
               "Merci d'avoir utilise notre application. Au revoir !\n");
    else
        printf("\nERREUR : la sauvegarde a echoue.\n");
}
