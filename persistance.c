#ifndef PERSISTANCE_H
#define PERSISTANCE_H

#include "depot.h"
#include "cinema.h"

/*
 * Persistance : INTERFACE de sauvegarde/chargement sur disque (pattern
 * Strategy / Repository de second niveau). L'application ne connait que cette
 * abstraction ; le format concret (XML, CSV, binaire, base SQL...) est
 * interchangeable sans impact (Ouvert/Ferme + Inversion des Dependances).
 */
typedef struct Persistance Persistance;

typedef struct {
    /* Renvoie 1 si succes, 0 sinon (ex : fichier introuvable). */
    int  (*charger)(Persistance *self, const char *chemin,
                    Depot *depot, Graphe *graphe);
    int  (*enregistrer)(Persistance *self, const char *chemin,
                        const Depot *depot, const Graphe *graphe);
    void (*detruire)(Persistance *self);
} MethodesPersistance;

struct Persistance {
    const MethodesPersistance *methodes;
};

int  persistance_charger(Persistance *self, const char *chemin,
                         Depot *depot, Graphe *graphe);
int  persistance_enregistrer(Persistance *self, const char *chemin,
                             const Depot *depot, const Graphe *graphe);
void persistance_detruire(Persistance *self);

#endif /* PERSISTANCE_H */