#ifndef CINEMA_H
#define CINEMA_H

#include "liste.h"

/*
 * Un cinema est un noeud du reseau de livraison. Chaque cinema possede un
 * identifiant entier unique (servant d'index logique pour le routage).
 */
typedef struct {
    int   id;
    char *nom;
    char *adresse;
} Cinema;

Cinema *cinema_creer(int id, const char *nom, const char *adresse);
void    cinema_detruire(Cinema *cinema);
void    cinema_detruireGenerique(void *cinema);

/*
 * Liaison NON orientee entre deux cinemas, ponderee par le temps moyen de
 * trajet en minutes : c'est la METRIQUE utilisee par les algorithmes de type
 * RIP / OSPF (l'equivalent du "cout" d'un lien reseau).
 */
typedef struct {
    int    idA;
    int    idB;
    double tempsMoyenMinutes;
} Liaison;

Liaison *liaison_creer(int idA, int idB, double tempsMoyenMinutes);
void     liaison_detruire(Liaison *liaison);
void     liaison_detruireGenerique(void *liaison);

/*
 * Graphe du reseau de cinemas : un ensemble de cinemas (noeuds) et de
 * liaisons (aretes ponderees). Represente par deux listes chainees, ce qui
 * evite tout tableau statique et permet d'ajouter des noeuds/aretes a volonte.
 */
typedef struct {
    Liste *cinemas;   /* Liste<Cinema*>  (proprietaire) */
    Liste *liaisons;  /* Liste<Liaison*> (proprietaire) */
} Graphe;

Graphe *graphe_creer(void);
void    graphe_detruire(Graphe *graphe);

void    graphe_ajouterCinema(Graphe *graphe, Cinema *cinema);
void    graphe_ajouterLiaison(Graphe *graphe, int idA, int idB, double tempsMoyenMinutes);

Cinema *graphe_trouverCinema(const Graphe *graphe, int id);
size_t  graphe_nombreCinemas(const Graphe *graphe);

#endif /* CINEMA_H */