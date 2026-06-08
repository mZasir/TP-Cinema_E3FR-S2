#include "liste.h"
#include "util.h"
#include <stdlib.h>

Liste *liste_creer(FoncteurDestruction detruireElement)
{
    Liste *liste = (Liste *)memoire_allouer(sizeof(Liste));
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
    liste->detruireElement = detruireElement;
    return liste;
}

void liste_ajouter(Liste *liste, void *element)
{
    Noeud *noeud;
    if (liste == NULL) {
        return;
    }
    noeud = (Noeud *)memoire_allouer(sizeof(Noeud));
    noeud->element = element;
    noeud->suivant = NULL;

    if (liste->queue == NULL) {
        liste->tete = noeud;
        liste->queue = noeud;
    } else {
        liste->queue->suivant = noeud;
        liste->queue = noeud;
    }
    liste->taille++;
}

void *liste_rechercher(const Liste *liste, Predicat predicat, const void *contexte)
{
    Noeud *courant;
    if (liste == NULL || predicat == NULL) {
        return NULL;
    }
    for (courant = liste->tete; courant != NULL; courant = courant->suivant) {
        if (predicat(courant->element, contexte)) {
            return courant->element;
        }
    }
    return NULL;
}

void liste_pourChaque(const Liste *liste, Visiteur visiteur, void *contexte)
{
    Noeud *courant;
    if (liste == NULL || visiteur == NULL) {
        return;
    }
    for (courant = liste->tete; courant != NULL; courant = courant->suivant) {
        visiteur(courant->element, contexte);
    }
}

int liste_supprimer(Liste *liste, Predicat predicat, const void *contexte)
{
    Noeud *courant;
    Noeud *precedent = NULL;

    if (liste == NULL || predicat == NULL) {
        return 0;
    }
    for (courant = liste->tete; courant != NULL; courant = courant->suivant) {
        if (predicat(courant->element, contexte)) {
            /* Rechainage. */
            if (precedent == NULL) {
                liste->tete = courant->suivant;
            } else {
                precedent->suivant = courant->suivant;
            }
            if (courant == liste->queue) {
                liste->queue = precedent;
            }
            /* Destruction eventuelle de l'element possede. */
            if (liste->detruireElement != NULL) {
                liste->detruireElement(courant->element);
            }
            free(courant);
            liste->taille--;
            return 1;
        }
        precedent = courant;
    }
    return 0;
}

size_t liste_taille(const Liste *liste)
{
    return (liste != NULL) ? liste->taille : 0;
}

void liste_detruire(Liste *liste)
{
    Noeud *courant;
    if (liste == NULL) {
        return;
    }
    courant = liste->tete;
    while (courant != NULL) {
        Noeud *aSupprimer = courant;
        courant = courant->suivant;
        if (liste->detruireElement != NULL) {
            liste->detruireElement(aSupprimer->element);
        }
        free(aSupprimer);
    }
    free(liste);
}