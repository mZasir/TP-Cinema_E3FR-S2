#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/*
 * Duplique une chaine en allouant la memoire necessaire.
 * Equivalent portable de strdup. Renvoie NULL si texte == NULL.
 * Le resultat doit etre libere avec free().
 */
char *chaine_dupliquer(const char *texte);

/* Alloue de la memoire et arrete proprement le programme en cas d'echec. */
void *memoire_allouer(size_t taille);

/*
 * Chaine de caracteres a croissance dynamique. Sert a construire un texte de
 * taille inconnue (resultats de routage) sans tableau statique, puis a le
 * fournir indifferemment a la console (fputs) ou a l'interface graphique.
 */
typedef struct {
    char  *donnees;
    size_t longueur;
    size_t capacite;
} ChaineDyn;

void  chainedyn_initialiser(ChaineDyn *chaine);
void  chainedyn_ajouter(ChaineDyn *chaine, const char *texte);
void  chainedyn_ajouterFormat(ChaineDyn *chaine, const char *format, ...);
/* Renvoie la chaine C construite (terminee par '\0'). Jamais NULL. */
const char *chainedyn_texte(const ChaineDyn *chaine);
void  chainedyn_liberer(ChaineDyn *chaine);

#endif /* UTIL_H */