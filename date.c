#include "date.h"
#include <stdio.h>

/* Noms des mois en francais, indexes a partir de 1. */
static const char *NOMS_MOIS[] = {
    "",         "janvier", "fevrier",  "mars",     "avril",   "mai",      "juin",
    "juillet",  "aout",    "septembre","octobre",  "novembre","decembre"
};

Date date_creer(int jour, int mois, int annee)
{
    Date date;
    date.jour = jour;
    date.mois = mois;
    date.annee = annee;
    return date;
}

void date_formater(Date date, char *tampon, size_t taille)
{
    const char *mois = "?";
    if (date.mois >= 1 && date.mois <= 12) {
        mois = NOMS_MOIS[date.mois];
    }
    snprintf(tampon, taille, "%d %s %d", date.jour, mois, date.annee);
}

void date_formaterIso(Date date, char *tampon, size_t taille)
{
    snprintf(tampon, taille, "%02d/%02d/%04d", date.jour, date.mois, date.annee);
}

int date_lireIso(const char *texte, Date *resultat)
{
    int jour = 0, mois = 0, annee = 0;
    if (texte == NULL || resultat == NULL) {
        return 0;
    }
    if (sscanf(texte, "%d/%d/%d", &jour, &mois, &annee) == 3) {
        *resultat = date_creer(jour, mois, annee);
        return 1;
    }
    return 0;
}