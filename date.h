#ifndef DATE_H
#define DATE_H

#include <stddef.h>

/*
 * Type valeur representant une date de naissance.
 * Volontairement simple (pas d'allocation) : une date se copie librement.
 */
typedef struct {
    int jour;   /* 1..31 */
    int mois;   /* 1..12 */
    int annee;  /* ex: 1962 */
} Date;

/* Construit une date. */
Date date_creer(int jour, int mois, int annee);

/*
 * Formate une date en francais ("10 mai 1962") dans le tampon fourni.
 * Le tampon doit faire au moins 32 octets.
 */
void date_formater(Date date, char *tampon, size_t taille);

/* Format compact pour la persistance : "JJ/MM/AAAA". */
void date_formaterIso(Date date, char *tampon, size_t taille);

/* Lit une date au format "JJ/MM/AAAA". Renvoie 1 si succes, 0 sinon. */
int date_lireIso(const char *texte, Date *resultat);

#endif /* DATE_H */