#include "cinema.h"
#include "util.h"
#include <stdlib.h>

/* --- Cinema --- */

Cinema *cinema_creer(int id, const char *nom, const char *adresse)
{
    Cinema *cinema = (Cinema *)memoire_allouer(sizeof(Cinema));
    cinema->id = id;
    cinema->nom = chaine_dupliquer(nom);
    cinema->adresse = chaine_dupliquer(adresse);
    return cinema;
}

void cinema_detruire(Cinema *cinema)
{
    if (cinema == NULL) {
        return;
    }
    free(cinema->nom);
    free(cinema->adresse);
    free(cinema);
}

void cinema_detruireGenerique(void *cinema)
{
    cinema_detruire((Cinema *)cinema);
}

/* --- Liaison --- */

Liaison *liaison_creer(int idA, int idB, double tempsMoyenMinutes)
{
    Liaison *liaison = (Liaison *)memoire_allouer(sizeof(Liaison));
    liaison->idA = idA;
    liaison->idB = idB;
    liaison->tempsMoyenMinutes = tempsMoyenMinutes;
    return liaison;
}

void liaison_detruire(Liaison *liaison)
{
    free(liaison);
}

void liaison_detruireGenerique(void *liaison)
{
    liaison_detruire((Liaison *)liaison);
}

/* --- Graphe --- */

Graphe *graphe_creer(void)
{
    Graphe *graphe = (Graphe *)memoire_allouer(sizeof(Graphe));
    graphe->cinemas = liste_creer(cinema_detruireGenerique);
    graphe->liaisons = liste_creer(liaison_detruireGenerique);
    return graphe;
}

void graphe_detruire(Graphe *graphe)
{
    if (graphe == NULL) {
        return;
    }
    liste_detruire(graphe->cinemas);
    liste_detruire(graphe->liaisons);
    free(graphe);
}

void graphe_ajouterCinema(Graphe *graphe, Cinema *cinema)
{
    liste_ajouter(graphe->cinemas, cinema);
}

void graphe_ajouterLiaison(Graphe *graphe, int idA, int idB, double tempsMoyenMinutes)
{
    liste_ajouter(graphe->liaisons, liaison_creer(idA, idB, tempsMoyenMinutes));
}

/* Predicat : le cinema a-t-il l'identifiant recherche ? */
static int cinema_aId(const void *element, const void *contexte)
{
    const Cinema *cinema = (const Cinema *)element;
    int id = *(const int *)contexte;
    return cinema->id == id;
}

Cinema *graphe_trouverCinema(const Graphe *graphe, int id)
{
    if (graphe == NULL) {
        return NULL;
    }
    return (Cinema *)liste_rechercher(graphe->cinemas, cinema_aId, &id);
}

size_t graphe_nombreCinemas(const Graphe *graphe)
{
    return (graphe != NULL) ? liste_taille(graphe->cinemas) : 0;
}