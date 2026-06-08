#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *chaine_dupliquer(const char *texte)
{
    char *copie;
    size_t longueur;

    if (texte == NULL) {
        return NULL;
    }
    longueur = strlen(texte) + 1;
    copie = (char *)malloc(longueur);
    if (copie == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante (chaine_dupliquer).\n");
        exit(EXIT_FAILURE);
    }
    memcpy(copie, texte, longueur);
    return copie;
}

void *memoire_allouer(size_t taille)
{
    void *bloc = malloc(taille);
    if (bloc == NULL) {
        fprintf(stderr, "Erreur : memoire insuffisante (memoire_allouer).\n");
        exit(EXIT_FAILURE);
    }
    return bloc;
}

/* --- Chaine dynamique --- */

#include <stdarg.h>

static void chainedyn_reserver(ChaineDyn *chaine, size_t supplement)
{
    size_t requis = chaine->longueur + supplement + 1; /* + '\0' */
    if (requis > chaine->capacite) {
        size_t nouvelle = (chaine->capacite == 0) ? 128 : chaine->capacite;
        while (nouvelle < requis) {
            nouvelle *= 2;
        }
        chaine->donnees = (char *)realloc(chaine->donnees, nouvelle);
        if (chaine->donnees == NULL) {
            fprintf(stderr, "Erreur : memoire insuffisante (ChaineDyn).\n");
            exit(EXIT_FAILURE);
        }
        chaine->capacite = nouvelle;
    }
}

void chainedyn_initialiser(ChaineDyn *chaine)
{
    chaine->donnees = NULL;
    chaine->longueur = 0;
    chaine->capacite = 0;
    chainedyn_reserver(chaine, 0);
    chaine->donnees[0] = '\0';
}

void chainedyn_ajouter(ChaineDyn *chaine, const char *texte)
{
    size_t n = strlen(texte);
    chainedyn_reserver(chaine, n);
    memcpy(chaine->donnees + chaine->longueur, texte, n + 1);
    chaine->longueur += n;
}

void chainedyn_ajouterFormat(ChaineDyn *chaine, const char *format, ...)
{
    va_list args;
    int n;
    char tampon[512];

    va_start(args, format);
    n = vsnprintf(tampon, sizeof tampon, format, args);
    va_end(args);

    if (n < 0) {
        return;
    }
    if ((size_t)n < sizeof tampon) {
        chainedyn_ajouter(chaine, tampon);
    } else {
        /* Texte plus long que le tampon : allocation a la juste taille. */
        char *grand = (char *)memoire_allouer((size_t)n + 1);
        va_start(args, format);
        vsnprintf(grand, (size_t)n + 1, format, args);
        va_end(args);
        chainedyn_ajouter(chaine, grand);
        free(grand);
    }
}

const char *chainedyn_texte(const ChaineDyn *chaine)
{
    return (chaine->donnees != NULL) ? chaine->donnees : "";
}

void chainedyn_liberer(ChaineDyn *chaine)
{
    free(chaine->donnees);
    chaine->donnees = NULL;
    chaine->longueur = 0;
    chaine->capacite = 0;
}