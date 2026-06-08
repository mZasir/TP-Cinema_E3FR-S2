#include "genre.h"
#include <string.h>
#include <strings.h>

const char *genre_versChaine(Genre genre)
{
    switch (genre) {
        case GENRE_ACTION:          return "Action";
        case GENRE_HORREUR:         return "Horreur";
        case GENRE_COMEDIE:         return "Comedie";
        case GENRE_DOCUMENTAIRE:    return "Documentaire";
        case GENRE_POLICIER:        return "Policier";
        case GENRE_DRAME:           return "Drame";
        case GENRE_ANIMATION:       return "Animation";
        case GENRE_SCIENCE_FICTION: return "Science-Fiction";
        default:                    return "Inconnu";
    }
}

Genre genre_depuisChaine(const char *texte)
{
    if (texte == NULL) {
        return GENRE_INCONNU;
    }
    if (strcasecmp(texte, "Action") == 0)              return GENRE_ACTION;
    if (strcasecmp(texte, "Horreur") == 0)             return GENRE_HORREUR;
    if (strcasecmp(texte, "Comedie") == 0)             return GENRE_COMEDIE;
    if (strcasecmp(texte, "Documentaire") == 0)        return GENRE_DOCUMENTAIRE;
    if (strcasecmp(texte, "Policier") == 0)            return GENRE_POLICIER;
    if (strcasecmp(texte, "Drame") == 0)               return GENRE_DRAME;
    if (strcasecmp(texte, "Animation") == 0)           return GENRE_ANIMATION;
    if (strcasecmp(texte, "Science-Fiction") == 0)     return GENRE_SCIENCE_FICTION;
    return GENRE_INCONNU;
}