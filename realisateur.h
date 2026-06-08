#ifndef REALISATEUR_H
#define REALISATEUR_H

#include "personne.h"

/*
 * Realisateur herite de Personne, au meme titre qu'Acteur.
 * Specialisation par le comportement : affichage "Fiche REALISATEUR".
 */
typedef struct {
    Personne base;
} Realisateur;

Realisateur *realisateur_creer(const char *nom, const char *prenom,
                               Date dateNaissance, const char *nationalite);

void realisateur_detruire(Realisateur *realisateur);

void realisateur_detruireGenerique(void *realisateur);

#endif /* REALISATEUR_H */