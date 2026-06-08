#include "service_film.h"
#include "util.h"
#include <stdlib.h>
#include <stdio.h>

struct ServiceFilm {
    Depot *depot;  /* reference (non possedee : c'est main qui gere le depot) */
};

ServiceFilm *service_film_creer(Depot *depot)
{
    ServiceFilm *service = (ServiceFilm *)memoire_allouer(sizeof(ServiceFilm));
    service->depot = depot;
    return service;
}

void service_film_detruire(ServiceFilm *service)
{
    free(service);  /* ne detruit pas le depot : propriete externe */
}

/* --- visiteurs d'affichage --- */

static void afficherFilmEtSeparateur(void *element, void *contexte)
{
    (void)contexte;
    film_afficher((Film *)element);
    printf("\n");
}

static void afficherAffichableEtSeparateur(void *element, void *contexte)
{
    (void)contexte;
    /* Polymorphisme : Personne (et ses sous-types) sont Affichable. */
    affichable_afficher((const Affichable *)element);
    printf("\n");
}

void service_film_listerFilms(const ServiceFilm *service)
{
    const Liste *films = depot_films(service->depot);
    if (liste_taille(films) == 0) {
        printf("Aucun film enregistre.\n");
        return;
    }
    printf("===== %zu FILM(S) =====\n\n", liste_taille(films));
    liste_pourChaque(films, afficherFilmEtSeparateur, NULL);
}

void service_film_listerRealisateurs(const ServiceFilm *service)
{
    const Liste *realisateurs = depot_realisateurs(service->depot);
    if (liste_taille(realisateurs) == 0) {
        printf("Aucun realisateur enregistre.\n");
        return;
    }
    printf("===== %zu REALISATEUR(S) =====\n\n", liste_taille(realisateurs));
    liste_pourChaque(realisateurs, afficherAffichableEtSeparateur, NULL);
}

void service_film_listerActeurs(const ServiceFilm *service)
{
    const Liste *acteurs = depot_acteurs(service->depot);
    if (liste_taille(acteurs) == 0) {
        printf("Aucun acteur enregistre.\n");
        return;
    }
    printf("===== %zu ACTEUR(S) =====\n\n", liste_taille(acteurs));
    liste_pourChaque(acteurs, afficherAffichableEtSeparateur, NULL);
}

Film *service_film_rechercherParTitre(const ServiceFilm *service, const char *titre)
{
    const Liste *films = depot_films(service->depot);
    return (Film *)liste_rechercher(films, film_titreCorrespond, titre);
}

/* Contexte de comptage/affichage pour la filmographie. */
typedef struct {
    const Realisateur *realisateur;
    int                nombre;
} ContexteFilmographie;

static void afficherSiRealisePar(void *element, void *contexte)
{
    Film *film = (Film *)element;
    ContexteFilmographie *ctx = (ContexteFilmographie *)contexte;
    if (film->realisateur == ctx->realisateur) {
        printf("  - %s (%d)\n", film->titre, film->annee);
        ctx->nombre++;
    }
}

void service_film_filmographieRealisateur(const ServiceFilm *service,
                                          const Realisateur *realisateur)
{
    const Personne *personne = (const Personne *)realisateur;
    ContexteFilmographie ctx;
    ctx.realisateur = realisateur;
    ctx.nombre = 0;

    printf("Filmographie de %s %s :\n", personne->prenom, personne->nom);
    liste_pourChaque(depot_films(service->depot), afficherSiRealisePar, &ctx);
    if (ctx.nombre == 0) {
        printf("  (aucun film enregistre)\n");
    }
}

const Liste *service_film_films(const ServiceFilm *service)
{
    return depot_films(service->depot);
}

const Liste *service_film_realisateurs(const ServiceFilm *service)
{
    return depot_realisateurs(service->depot);
}

const Liste *service_film_acteurs(const ServiceFilm *service)
{
    return depot_acteurs(service->depot);
}