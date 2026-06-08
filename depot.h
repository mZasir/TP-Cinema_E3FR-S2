#ifndef DEPOT_H
#define DEPOT_H

#include "film.h"
#include "acteur.h"
#include "realisateur.h"
#include "liste.h"

/*
 * Depot : INTERFACE d'acces aux donnees (pattern Repository / DAO).
 *
 * Les services metier dependent de cette abstraction, jamais d'une
 * implementation concrete : c'est le principe d'Inversion des Dependances (D
 * de SOLID). On peut ainsi remplacer le stockage en memoire par une base de
 * donnees, un cache, etc., sans toucher au reste de l'application.
 *
 * Simulation d'interface en C : une table de methodes (vtable) embarquee.
 */
typedef struct Depot Depot;

typedef struct {
    void          (*ajouterFilm)(Depot *depot, Film *film);
    void          (*ajouterActeur)(Depot *depot, Acteur *acteur);
    void          (*ajouterRealisateur)(Depot *depot, Realisateur *realisateur);
    const Liste  *(*films)(const Depot *depot);
    const Liste  *(*acteurs)(const Depot *depot);
    const Liste  *(*realisateurs)(const Depot *depot);
    void          (*detruire)(Depot *depot);
} MethodesDepot;

struct Depot {
    const MethodesDepot *methodes;
};

/* Fonctions d'aide qui delegent a l'implementation (lisibilite de l'appelant). */
void          depot_ajouterFilm(Depot *depot, Film *film);
void          depot_ajouterActeur(Depot *depot, Acteur *acteur);
void          depot_ajouterRealisateur(Depot *depot, Realisateur *realisateur);
const Liste  *depot_films(const Depot *depot);
const Liste  *depot_acteurs(const Depot *depot);
const Liste  *depot_realisateurs(const Depot *depot);
void          depot_detruire(Depot *depot);

#endif /* DEPOT_H */