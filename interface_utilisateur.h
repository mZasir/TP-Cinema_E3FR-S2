#ifndef INTERFACE_UTILISATEUR_H
#define INTERFACE_UTILISATEUR_H

#include "application.h"

/*
 * InterfaceUtilisateur : abstraction d'une interface homme-machine.
 *
 * Deux implementations interchangeables existent : console et graphique
 * (GTK). Le programme principal ne depend que de cette abstraction et peut
 * basculer de l'une a l'autre (Inversion des Dependances + Ouvert/Ferme :
 * ajouter une 3e IHM ne modifierait pas main).
 */
typedef struct InterfaceUtilisateur InterfaceUtilisateur;

/* Code renvoye par une IHM lorsqu'elle se termine. */
typedef enum {
    UI_QUITTER,   /* fermer l'application */
    UI_BASCULER   /* revenir au choix d'interface (changer de mode) */
} CodeSortieUI;

typedef struct {
    CodeSortieUI (*demarrer)(InterfaceUtilisateur *self, Application *app);
    void         (*detruire)(InterfaceUtilisateur *self);
} MethodesInterfaceUtilisateur;

struct InterfaceUtilisateur {
    const MethodesInterfaceUtilisateur *methodes;
};

CodeSortieUI interface_utilisateur_demarrer(InterfaceUtilisateur *self, Application *app);
void         interface_utilisateur_detruire(InterfaceUtilisateur *self);

#endif /* INTERFACE_UTILISATEUR_H */