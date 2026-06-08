#include "realisateur.h"
#include "util.h"
#include <stdlib.h>

static void realisateur_afficher(const Affichable *element)
{
    const Personne *personne = (const Personne *)element;
    personne_afficherFiche(personne, "REALISATEUR");
}

static const InterfaceAffichable METHODES_REALISATEUR = {
    realisateur_afficher
};

Realisateur *realisateur_creer(const char *nom, const char *prenom,
                               Date dateNaissance, const char *nationalite)
{
    Realisateur *realisateur = (Realisateur *)memoire_allouer(sizeof(Realisateur));
    personne_initialiser(&realisateur->base, &METHODES_REALISATEUR,
                         nom, prenom, dateNaissance, nationalite);
    return realisateur;
}

void realisateur_detruire(Realisateur *realisateur)
{
    if (realisateur == NULL) {
        return;
    }
    personne_liberer(&realisateur->base);
    free(realisateur);
}

void realisateur_detruireGenerique(void *realisateur)
{
    realisateur_detruire((Realisateur *)realisateur);
}