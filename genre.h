#ifndef GENRE_H
#define GENRE_H

/*
 * Un film possede au maximum un genre (cf. sujet).
 * GENRE_INCONNU sert de valeur par defaut / de sentinelle.
 */
typedef enum {
    GENRE_ACTION,
    GENRE_HORREUR,
    GENRE_COMEDIE,
    GENRE_DOCUMENTAIRE,
    GENRE_POLICIER,
    GENRE_DRAME,
    GENRE_ANIMATION,
    GENRE_SCIENCE_FICTION,
    GENRE_INCONNU
} Genre;

/* Libelle francais lisible d'un genre ("Action", "Science-Fiction", ...). */
const char *genre_versChaine(Genre genre);

/* Conversion inverse, tolerante a la casse. Renvoie GENRE_INCONNU si non reconnu. */
Genre genre_depuisChaine(const char *texte);

#endif /* GENRE_H */