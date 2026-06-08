#include "depot.h"

void depot_ajouterFilm(Depot *depot, Film *film)
{
    depot->methodes->ajouterFilm(depot, film);
}

void depot_ajouterActeur(Depot *depot, Acteur *acteur)
{
    depot->methodes->ajouterActeur(depot, acteur);
}

void depot_ajouterRealisateur(Depot *depot, Realisateur *realisateur)
{
    depot->methodes->ajouterRealisateur(depot, realisateur);
}

const Liste *depot_films(const Depot *depot)
{
    return depot->methodes->films(depot);
}

const Liste *depot_acteurs(const Depot *depot)
{
    return depot->methodes->acteurs(depot);
}

const Liste *depot_realisateurs(const Depot *depot)
{
    return depot->methodes->realisateurs(depot);
}

void depot_detruire(Depot *depot)
{
    if (depot != NULL) {
        depot->methodes->detruire(depot);
    }
}