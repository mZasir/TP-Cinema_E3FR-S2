#include "acteur.h"
#include "util.h"
#include <stdlib.h>

/* Implementation polymorphe de afficher() pour un acteur. */
static void acteur_afficher(const Affichable *element)
{
    /* element pointe en realite sur un Acteur, dont le 1er champ est Personne. */
    const Personne *personne = (const Personne *)element;
    personne_afficherFiche(personne, "ACTEUR");
}

/* Table virtuelle partagee par tous les acteurs (constante, donc en lecture seule). */
static const InterfaceAffichable METHODES_ACTEUR = {
    acteur_afficher
};

Acteur *acteur_creer(const char *nom, const char *prenom,
                     Date dateNaissance, const char *nationalite)
{
    Acteur *acteur = (Acteur *)memoire_allouer(sizeof(Acteur));
    personne_initialiser(&acteur->base, &METHODES_ACTEUR,
                         nom, prenom, dateNaissance, nationalite);
    return acteur;
}

void acteur_detruire(Acteur *acteur)
{
    if (acteur == NULL) {
        return;
    }
    personne_liberer(&acteur->base);
    free(acteur);
}

void acteur_detruireGenerique(void *acteur)
{
    acteur_detruire((Acteur *)acteur);
}