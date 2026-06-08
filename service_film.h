#ifndef SERVICE_FILM_H
#define SERVICE_FILM_H

#include "depot.h"
#include "film.h"
#include "realisateur.h"

/*
 * ServiceFilm : couche metier (cas d'usage). Une seule responsabilite : offrir
 * les "requetes" demandees par le sujet (lister, rechercher, etablir une
 * filmographie). Il depend du Depot (abstraction), pas d'un stockage concret.
 */
typedef struct ServiceFilm ServiceFilm;

ServiceFilm *service_film_creer(Depot *depot);
void         service_film_detruire(ServiceFilm *service);

/* Affiche la fiche de tous les films (requete : affichage de tous les films). */
void service_film_listerFilms(const ServiceFilm *service);

/* Affiche la fiche de tous les realisateurs. */
void service_film_listerRealisateurs(const ServiceFilm *service);

/* Affiche la fiche de tous les acteurs. */
void service_film_listerActeurs(const ServiceFilm *service);

/* Recherche un film par titre (insensible a la casse). Renvoie NULL si absent. */
Film *service_film_rechercherParTitre(const ServiceFilm *service, const char *titre);

/*
 * Etablit et affiche la filmographie d'un realisateur en parcourant les films
 * (et non en stockant la liste dans la personne) : illustration de la
 * normalisation evoquee par le sujet.
 */
void service_film_filmographieRealisateur(const ServiceFilm *service,
                                          const Realisateur *realisateur);

/* Acces (lecture seule) aux collections pour la couche d'interface. */
const Liste *service_film_films(const ServiceFilm *service);
const Liste *service_film_realisateurs(const ServiceFilm *service);
const Liste *service_film_acteurs(const ServiceFilm *service);

#endif /* SERVICE_FILM_H */