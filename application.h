#ifndef APPLICATION_H
#define APPLICATION_H

#include "depot.h"
#include "cinema.h"
#include "service_film.h"
#include "service_routage.h"
#include "persistance.h"

/*
 * Application : facade regroupant les donnees (depot, graphe), les services
 * metier et la persistance. Les interfaces utilisateur ne dependent que de
 * cette facade, ce qui evite de propager partout une longue liste de
 * parametres et concentre la composition des objets en un seul endroit.
 */
typedef struct {
    Depot              *depot;
    Graphe             *graphe;
    ServiceFilm        *serviceFilm;
    ServiceRoutage     *serviceRoutage;
    Persistance        *persistance;
    AlgorithmeRoutage  *algorithmeCourant;
    const char         *cheminDonnees;
} Application;

/*
 * Initialise l'application : cree depot/graphe/services, choisit Dijkstra par
 * defaut, puis charge les donnees depuis cheminDonnees si le fichier existe ;
 * sinon installe un jeu de donnees d'exemple.
 */
void application_initialiser(Application *app, const char *cheminDonnees);

/* Recharge les donnees depuis le fichier (reinitialise depot, graphe, services). */
int application_recharger(Application *app);

/* Enregistre l'etat courant dans le fichier de donnees. */
int application_enregistrer(const Application *app);

/* Libere toutes les ressources de l'application. */
void application_liberer(Application *app);

#endif /* APPLICATION_H */