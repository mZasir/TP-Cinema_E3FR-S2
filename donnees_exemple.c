#include "donnees_exemple.h"
#include "film.h"
#include "acteur.h"
#include "realisateur.h"

void donnees_exemple_installer(Depot *depot, Graphe *graphe)
{
    /* --- Realisateur --- */
    Realisateur *fincher = realisateur_creer("Fincher", "David",
                                             date_creer(10, 5, 1962), "americaine");
    depot_ajouterRealisateur(depot, fincher);

    /* --- Acteurs (partages entre plusieurs films, stockes une seule fois) --- */
    Acteur *pitt    = acteur_creer("Pitt",          "Brad",    date_creer(18, 12, 1963), "americaine");
    Acteur *norton  = acteur_creer("Norton",        "Edward",  date_creer(18,  8, 1969), "americaine");
    Acteur *carter  = acteur_creer("Bonham Carter", "Helena",  date_creer(26,  5, 1966), "britannique");
    Acteur *freeman = acteur_creer("Freeman",       "Morgan",  date_creer( 1,  6, 1937), "americaine");
    Acteur *paltrow = acteur_creer("Paltrow",       "Gwyneth", date_creer(27,  9, 1972), "americaine");
    Acteur *douglas = acteur_creer("Douglas",       "Michael", date_creer(25,  9, 1944), "americaine");
    Acteur *penn    = acteur_creer("Penn",          "Sean",    date_creer(17,  8, 1960), "americaine");

    depot_ajouterActeur(depot, pitt);
    depot_ajouterActeur(depot, norton);
    depot_ajouterActeur(depot, carter);
    depot_ajouterActeur(depot, freeman);
    depot_ajouterActeur(depot, paltrow);
    depot_ajouterActeur(depot, douglas);
    depot_ajouterActeur(depot, penn);

    /* --- Films (referencent realisateur et acteurs sans duplication) --- */
    {
        Film *fightClub = film_creer("Fight Club", 1999, fincher, 135, GENRE_ACTION);
        film_ajouterActeur(fightClub, pitt);
        film_ajouterActeur(fightClub, norton);
        film_ajouterActeur(fightClub, carter);
        depot_ajouterFilm(depot, fightClub);

        Film *seven = film_creer("Seven", 1995, fincher, 127, GENRE_POLICIER);
        film_ajouterActeur(seven, pitt);
        film_ajouterActeur(seven, freeman);
        film_ajouterActeur(seven, paltrow);
        depot_ajouterFilm(depot, seven);

        Film *theGame = film_creer("The Game", 1997, fincher, 129, GENRE_DRAME);
        film_ajouterActeur(theGame, douglas);
        film_ajouterActeur(theGame, penn);
        depot_ajouterFilm(depot, theGame);
    }

    /* --- Reseau de cinemas (autour de l'ESIEE, est parisien) --- */
    graphe_ajouterCinema(graphe, cinema_creer(1, "Pathe Noisy-le-Grand",  "Les Arcades, Noisy-le-Grand"));
    graphe_ajouterCinema(graphe, cinema_creer(2, "UGC Cine Cite Bercy",   "2 Cour Saint-Emilion, Paris 12e"));
    graphe_ajouterCinema(graphe, cinema_creer(3, "Le Melies Montreuil",   "12 Place Jean-Jaures, Montreuil"));
    graphe_ajouterCinema(graphe, cinema_creer(4, "UGC Rosny 2",           "Centre Rosny 2, Rosny-sous-Bois"));
    graphe_ajouterCinema(graphe, cinema_creer(5, "Pathe Val d'Europe",    "4 Cours du Danube, Serris"));

    /* Liaisons ponderees par le temps moyen de trajet (minutes). */
    graphe_ajouterLiaison(graphe, 1, 4, 12.0); /* Noisy   <-> Rosny      */
    graphe_ajouterLiaison(graphe, 1, 5, 20.0); /* Noisy   <-> Val d'Europe */
    graphe_ajouterLiaison(graphe, 1, 2, 25.0); /* Noisy   <-> Bercy      */
    graphe_ajouterLiaison(graphe, 4, 3, 10.0); /* Rosny   <-> Montreuil  */
    graphe_ajouterLiaison(graphe, 4, 2, 18.0); /* Rosny   <-> Bercy      */
    graphe_ajouterLiaison(graphe, 3, 2, 12.0); /* Montreuil <-> Bercy    */
    graphe_ajouterLiaison(graphe, 2, 5, 35.0); /* Bercy   <-> Val d'Europe */
}