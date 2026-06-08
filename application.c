#include "application.h"
#include "depot_memoire.h"
#include "persistance_xml.h"
#include "donnees_exemple.h"
#include <stdio.h>

/* Construit depot, graphe et services a partir de zero. */
static void construireNoyau(Application *app)
{
    app->depot = depot_memoire_creer();
    app->graphe = graphe_creer();
    app->serviceFilm = service_film_creer(app->depot);
    app->serviceRoutage = service_routage_creer(app->graphe, app->algorithmeCourant);
}

/* Detruit services puis donnees (ordre respectant la propriete memoire). */
static void detruireNoyau(Application *app)
{
    service_film_detruire(app->serviceFilm);
    service_routage_detruire(app->serviceRoutage);
    depot_detruire(app->depot);
    graphe_detruire(app->graphe);
}

void application_initialiser(Application *app, const char *cheminDonnees)
{
    app->cheminDonnees = cheminDonnees;
    app->algorithmeCourant = algorithme_dijkstra();  /* OSPF par defaut */
    app->persistance = persistance_xml_creer();
    construireNoyau(app);

    if (persistance_charger(app->persistance, cheminDonnees, app->depot, app->graphe)) {
        printf("Donnees chargees depuis \"%s\".\n", cheminDonnees);
    } else {
        printf("Aucun fichier \"%s\" : chargement du jeu d'exemple.\n", cheminDonnees);
        donnees_exemple_installer(app->depot, app->graphe);
    }
}

int application_recharger(Application *app)
{
    int succes;
    detruireNoyau(app);
    construireNoyau(app);
    succes = persistance_charger(app->persistance, app->cheminDonnees, app->depot, app->graphe);
    if (!succes) {
        donnees_exemple_installer(app->depot, app->graphe);
    }
    return succes;
}

int application_enregistrer(const Application *app)
{
    return persistance_enregistrer(app->persistance, app->cheminDonnees,
                                   app->depot, app->graphe);
}

void application_liberer(Application *app)
{
    detruireNoyau(app);
    persistance_detruire(app->persistance);
}