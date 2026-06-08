#ifndef DONNEES_EXEMPLE_H
#define DONNEES_EXEMPLE_H

#include "depot.h"
#include "cinema.h"

/*
 * Remplit le depot (films/acteurs/realisateurs) et le graphe (cinemas et
 * liaisons autour de l'ESIEE / Marne-la-Vallee) avec un jeu de donnees
 * d'exemple, utilise au premier lancement faute de fichier de sauvegarde.
 */
void donnees_exemple_installer(Depot *depot, Graphe *graphe);

#endif /* DONNEES_EXEMPLE_H */