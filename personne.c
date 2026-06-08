#include "personne.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void personne_initialiser(Personne *personne,
                          const InterfaceAffichable *methodes,
                          const char *nom, const char *prenom,
                          Date dateNaissance, const char *nationalite)
{
    personne->base.methodes = methodes;
    personne->nom         = chaine_dupliquer(nom);
    personne->prenom      = chaine_dupliquer(prenom);
    personne->dateNaissance = dateNaissance;
    personne->nationalite = chaine_dupliquer(nationalite);
}

void personne_liberer(Personne *personne)
{
    if (personne == NULL) {
        return;
    }
    free(personne->nom);
    free(personne->prenom);
    free(personne->nationalite);
    personne->nom = NULL;
    personne->prenom = NULL;
    personne->nationalite = NULL;
}

int personne_comparerParNom(const void *a, const void *b)
{
    const Personne *pa = (const Personne *)a;
    const Personne *pb = (const Personne *)b;
    int resultat = strcmp(pa->nom, pb->nom);
    if (resultat == 0) {
        resultat = strcmp(pa->prenom, pb->prenom);
    }
    return resultat;
}

void personne_afficherFiche(const Personne *personne, const char *libelleRole)
{
    char dateLisible[32];
    date_formater(personne->dateNaissance, dateLisible, sizeof dateLisible);

    printf("  Fiche %s\n", libelleRole);
    printf("  Nom : %s %s\n", personne->prenom, personne->nom);
    printf("  Date de naissance : %s\n", dateLisible);
    printf("  Nationalite : %s\n", personne->nationalite);
}