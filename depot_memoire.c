#include "depot_memoire.h"
#include "util.h"
#include <stdlib.h>

/*
 * Structure concrete : "herite" de Depot en le placant en premier champ.
 * Le code client ne manipule que le Depot* (abstraction).
 */
typedef struct {
    Depot  base;          /* doit rester en premier */
    Liste *films;         /* possede les films */
    Liste *acteurs;       /* possede les acteurs */
    Liste *realisateurs;  /* possede les realisateurs */
} DepotMemoire;

static void depotMemoire_ajouterFilm(Depot *depot, Film *film)
{
    DepotMemoire *concret = (DepotMemoire *)depot;
    liste_ajouter(concret->films, film);
}

static void depotMemoire_ajouterActeur(Depot *depot, Acteur *acteur)
{
    DepotMemoire *concret = (DepotMemoire *)depot;
    liste_ajouter(concret->acteurs, acteur);
}

static void depotMemoire_ajouterRealisateur(Depot *depot, Realisateur *realisateur)
{
    DepotMemoire *concret = (DepotMemoire *)depot;
    liste_ajouter(concret->realisateurs, realisateur);
}

static const Liste *depotMemoire_films(const Depot *depot)
{
    return ((const DepotMemoire *)depot)->films;
}

static const Liste *depotMemoire_acteurs(const Depot *depot)
{
    return ((const DepotMemoire *)depot)->acteurs;
}

static const Liste *depotMemoire_realisateurs(const Depot *depot)
{
    return ((const DepotMemoire *)depot)->realisateurs;
}

static void depotMemoire_detruire(Depot *depot)
{
    DepotMemoire *concret = (DepotMemoire *)depot;
    /* Ordre : films d'abord (ne libere pas les personnes), puis les personnes. */
    liste_detruire(concret->films);
    liste_detruire(concret->acteurs);
    liste_detruire(concret->realisateurs);
    free(concret);
}

/* Table de methodes unique partagee par toutes les instances. */
static const MethodesDepot METHODES_DEPOT_MEMOIRE = {
    depotMemoire_ajouterFilm,
    depotMemoire_ajouterActeur,
    depotMemoire_ajouterRealisateur,
    depotMemoire_films,
    depotMemoire_acteurs,
    depotMemoire_realisateurs,
    depotMemoire_detruire
};

Depot *depot_memoire_creer(void)
{
    DepotMemoire *concret = (DepotMemoire *)memoire_allouer(sizeof(DepotMemoire));
    concret->base.methodes = &METHODES_DEPOT_MEMOIRE;
    concret->films        = liste_creer(film_detruireGenerique);
    concret->acteurs      = liste_creer(acteur_detruireGenerique);
    concret->realisateurs = liste_creer(realisateur_detruireGenerique);
    return (Depot *)concret;
}