#ifndef PERSONNE_H
#define PERSONNE_H

#include "date.h"
#include "affichable.h"

/*
 * Personne : classe de base abstraite d'Acteur et de Realisateur.
 *
 * Hierarchie d'heritage :   Affichable  ->  Personne  ->  Acteur / Realisateur
 *
 * Le champ "base" de type Affichable est place EN PREMIER : ainsi un
 * (Personne*) est utilisable la ou un (Affichable*) est attendu, et de meme un
 * (Acteur*) ou (Realisateur*) est utilisable comme (Personne*).
 *
 * Un acteur et un realisateur partagent exactement les memes attributs (nom,
 * prenom, date de naissance, nationalite) : la factorisation dans Personne
 * evite la duplication de code (principe DRY) et le polymorphisme permet un
 * affichage specifique a chaque sous-type.
 */
typedef struct {
    Affichable base;       /* interface Affichable (doit rester en 1er) */
    char *nom;
    char *prenom;
    Date  dateNaissance;
    char *nationalite;
} Personne;

/*
 * "Constructeur" de base, appele par les constructeurs des sous-types.
 * methodes : la vtable d'affichage propre au sous-type (cf. polymorphisme).
 * Les chaines sont dupliquees : Personne devient proprietaire de ses champs.
 */
void personne_initialiser(Personne *personne,
                          const InterfaceAffichable *methodes,
                          const char *nom, const char *prenom,
                          Date dateNaissance, const char *nationalite);

/* Libere les champs internes (pas le bloc Personne lui-meme). */
void personne_liberer(Personne *personne);

/* Comparateur (capacite Comparable) : compare deux personnes par nom puis prenom. */
int personne_comparerParNom(const void *a, const void *b);

/*
 * Affiche le bloc commun d'une fiche personne, precede du libelle de role
 * fourni ("ACTEUR" ou "REALISATEUR"). Utilise par les afficheurs des sous-types.
 */
void personne_afficherFiche(const Personne *personne, const char *libelleRole);

#endif /* PERSONNE_H */