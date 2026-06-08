#ifndef LISTE_H
#define LISTE_H

#include <stddef.h>
#include "comparable.h"

/*
 * Liste lineaire simplement chainee et GENERIQUE (elements de type void*).
 *
 * Choix impose par le sujet : structure chainee a allocation dynamique
 * (aucun tableau statique). La genericite (void*) permet de reutiliser la
 * meme implementation pour les films, les acteurs et les realisateurs :
 * une seule responsabilite (gerer le chainage), conformement a SRP, et
 * extensible sans modification grace aux callbacks (principe Ouvert/Ferme).
 */

typedef struct Noeud {
    void          *element;
    struct Noeud  *suivant;
} Noeud;

/* Foncteur appele pour liberer un element lors de la destruction de la liste. */
typedef void (*FoncteurDestruction)(void *element);

/*
 * Predicat de recherche/suppression.
 * Renvoie une valeur non nulle si l'element satisfait la condition.
 * contexte : donnee libre transmise a chaque appel (cle de recherche, etc.).
 */
typedef int (*Predicat)(const void *element, const void *contexte);

/* Visiteur applique a chaque element lors d'un parcours. */
typedef void (*Visiteur)(void *element, void *contexte);

typedef struct {
    Noeud               *tete;
    Noeud               *queue;            /* pour un ajout en O(1) en fin */
    size_t               taille;
    FoncteurDestruction  detruireElement;  /* peut etre NULL (elements non possedes) */
} Liste;

/*
 * Cree une liste vide. detruireElement est appele sur chaque element lors de
 * liste_detruire ; passer NULL si la liste ne possede pas ses elements.
 */
Liste *liste_creer(FoncteurDestruction detruireElement);

/* Ajoute un element en fin de liste (O(1)). */
void liste_ajouter(Liste *liste, void *element);

/* Renvoie le premier element satisfaisant le predicat, ou NULL. */
void *liste_rechercher(const Liste *liste, Predicat predicat, const void *contexte);

/* Applique le visiteur a chaque element, dans l'ordre. */
void liste_pourChaque(const Liste *liste, Visiteur visiteur, void *contexte);

/*
 * Supprime le premier element satisfaisant le predicat. Si la liste possede
 * ses elements (detruireElement non NULL), l'element est detruit.
 * Renvoie 1 si un element a ete supprime, 0 sinon.
 */
int liste_supprimer(Liste *liste, Predicat predicat, const void *contexte);

/* Nombre d'elements. */
size_t liste_taille(const Liste *liste);

/* Detruit la liste (et ses elements si detruireElement non NULL). */
void liste_detruire(Liste *liste);

#endif /* LISTE_H */