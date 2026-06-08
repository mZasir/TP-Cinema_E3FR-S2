#ifndef ACTEUR_H
#define ACTEUR_H

#include "personne.h"

/*
 * Acteur herite de Personne (Personne place en premier => sous-typage).
 * Aucun attribut supplementaire dans ce modele : la specialisation se fait
 * par le comportement (affichage "Fiche ACTEUR" via polymorphisme).
 */
typedef struct {
    Personne base;
} Acteur;

/* Construit un acteur alloue dynamiquement. A liberer avec acteur_detruire. */
Acteur *acteur_creer(const char *nom, const char *prenom,
                     Date dateNaissance, const char *nationalite);

/* Libere un acteur et ses champs. */
void acteur_detruire(Acteur *acteur);

/* Foncteur de destruction compatible avec la liste generique (void*). */
void acteur_detruireGenerique(void *acteur);

#endif /* ACTEUR_H */