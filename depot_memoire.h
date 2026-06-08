#ifndef DEPOT_MEMOIRE_H
#define DEPOT_MEMOIRE_H

#include "depot.h"

/*
 * Implementation concrete du Depot stockant les donnees en memoire vive a
 * l'aide de trois listes chainees (films, acteurs, realisateurs).
 *
 * Gestion de la propriete memoire :
 *   - la liste des films possede ses films (mais film_detruire ne libere PAS
 *     les personnes referencees) ;
 *   - les listes d'acteurs et de realisateurs possedent les personnes.
 * La destruction libere d'abord les films, puis les personnes : aucune
 * double liberation, aucune fuite.
 */
Depot *depot_memoire_creer(void);

#endif /* DEPOT_MEMOIRE_H */