#include "film.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdio.h>

/* --- affichage polymorphe --- */

static void film_afficher_vtable(const Affichable *element)
{
    film_afficher((const Film *)element);
}

static const InterfaceAffichable METHODES_FILM = {
    film_afficher_vtable
};

/* --- construction / destruction --- */

Film *film_creer(const char *titre, int annee, Realisateur *realisateur,
                 int dureeMinutes, Genre genre)
{
    Film *film = (Film *)memoire_allouer(sizeof(Film));
    film->base.methodes = &METHODES_FILM;
    film->titre        = chaine_dupliquer(titre);
    film->annee        = annee;
    film->realisateur  = realisateur;          /* reference, pas de copie */
    film->dureeMinutes = dureeMinutes;
    film->genre        = genre;
    film->nbActeurs    = 0;
    /* Tableau dynamique de FILM_MAX_ACTEURS references (pas de tableau statique). */
    film->acteurs = (Acteur **)memoire_allouer(sizeof(Acteur *) * FILM_MAX_ACTEURS);
    return film;
}

int film_ajouterActeur(Film *film, Acteur *acteur)
{
    if (film == NULL || acteur == NULL) {
        return 0;
    }
    if (film->nbActeurs >= FILM_MAX_ACTEURS) {
        return 0;
    }
    film->acteurs[film->nbActeurs] = acteur;   /* reference partagee */
    film->nbActeurs++;
    return 1;
}

void film_detruire(Film *film)
{
    if (film == NULL) {
        return;
    }
    free(film->titre);
    free(film->acteurs);   /* libere le tableau de pointeurs, pas les acteurs */
    free(film);
}

void film_detruireGenerique(void *film)
{
    film_detruire((Film *)film);
}

/* --- affichage detaille --- */

void film_formater(const Film *film, ChaineDyn *sortie)
{
    int i;
    Personne *real;

    if (film == NULL) {
        return;
    }

    chainedyn_ajouter(sortie, "  Fiche FILM\n");
    chainedyn_ajouterFormat(sortie, "  %s (%d)\n", film->titre, film->annee);

    real = (Personne *)film->realisateur;  /* Realisateur derive de Personne */
    if (real != NULL) {
        chainedyn_ajouterFormat(sortie, "  Realisateur : %s %s\n", real->prenom, real->nom);
    } else {
        chainedyn_ajouter(sortie, "  Realisateur : inconnu\n");
    }

    chainedyn_ajouter(sortie, "  Acteurs : ");
    for (i = 0; i < film->nbActeurs; i++) {
        Personne *acteur = (Personne *)film->acteurs[i];
        chainedyn_ajouterFormat(sortie, "%s %s", acteur->prenom, acteur->nom);
        if (i < film->nbActeurs - 1) {
            chainedyn_ajouter(sortie, ", ");
        }
    }
    chainedyn_ajouter(sortie, "\n");

    chainedyn_ajouterFormat(sortie, "  Duree : %dh%02d\n",
                            film->dureeMinutes / 60, film->dureeMinutes % 60);
    chainedyn_ajouterFormat(sortie, "  Genre : %s\n", genre_versChaine(film->genre));
}

void film_afficher(const Film *film)
{
    ChaineDyn texte;
    chainedyn_initialiser(&texte);
    film_formater(film, &texte);
    fputs(chainedyn_texte(&texte), stdout);
    chainedyn_liberer(&texte);
}

/* --- capacites de comparaison / recherche --- */

int film_comparerParTitre(const void *a, const void *b)
{
    const Film *fa = (const Film *)a;
    const Film *fb = (const Film *)b;
    return strcmp(fa->titre, fb->titre);
}

int film_titreCorrespond(const void *element, const void *contexte)
{
    const Film *film = (const Film *)element;
    const char *titreRecherche = (const char *)contexte;
    return strcasecmp(film->titre, titreRecherche) == 0;
}

int film_realisateurEgal(const void *element, const void *contexte)
{
    const Film *film = (const Film *)element;
    return (const void *)film->realisateur == contexte;
}