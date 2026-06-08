#include "persistance_xml.h"
#include "util.h"
#include "film.h"
#include "acteur.h"
#include "realisateur.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* ===================================================================== */
/*  Petite table d'association (id texte -> pointeur) pour le chargement */
/* ===================================================================== */

typedef struct {
    char **cles;     /* copies des identifiants */
    void **valeurs;  /* pointeurs associes */
    int    taille;
    int    capacite;
} TableAssoc;

static void table_initialiser(TableAssoc *table)
{
    table->cles = NULL;
    table->valeurs = NULL;
    table->taille = 0;
    table->capacite = 0;
}

static void table_ajouter(TableAssoc *table, const char *cle, void *valeur)
{
    if (table->taille == table->capacite) {
        int nouvelle = (table->capacite == 0) ? 8 : table->capacite * 2;
        table->cles = (char **)realloc(table->cles, sizeof(char *) * (size_t)nouvelle);
        table->valeurs = (void **)realloc(table->valeurs, sizeof(void *) * (size_t)nouvelle);
        if (table->cles == NULL || table->valeurs == NULL) {
            fprintf(stderr, "Erreur memoire (table d'association).\n");
            exit(EXIT_FAILURE);
        }
        table->capacite = nouvelle;
    }
    table->cles[table->taille] = chaine_dupliquer(cle);
    table->valeurs[table->taille] = valeur;
    table->taille++;
}

static void *table_obtenir(const TableAssoc *table, const char *cle)
{
    int i;
    for (i = 0; i < table->taille; i++) {
        if (strcmp(table->cles[i], cle) == 0) {
            return table->valeurs[i];
        }
    }
    return NULL;
}

static void table_liberer(TableAssoc *table)
{
    int i;
    for (i = 0; i < table->taille; i++) {
        free(table->cles[i]);
    }
    free(table->cles);
    free(table->valeurs);
}

/* ===================================================================== */
/*  Outils d'analyse de ligne XML                                        */
/* ===================================================================== */

/* Extrait la valeur de l'attribut nom (forme nom="valeur"). Renvoie 1 si trouve. */
static int lireAttribut(const char *ligne, const char *nom, char *tampon, size_t taille)
{
    char motif[64];
    const char *debut;
    const char *fin;
    size_t longueur;

    snprintf(motif, sizeof motif, "%s=\"", nom);
    debut = strstr(ligne, motif);
    if (debut == NULL) {
        return 0;
    }
    debut += strlen(motif);
    fin = strchr(debut, '"');
    if (fin == NULL) {
        return 0;
    }
    longueur = (size_t)(fin - debut);
    if (longueur >= taille) {
        longueur = taille - 1;
    }
    memcpy(tampon, debut, longueur);
    tampon[longueur] = '\0';
    return 1;
}

/* ===================================================================== */
/*  Ecriture                                                             */
/* ===================================================================== */

/* Cherche l'indice d'un pointeur dans un tableau de pointeurs, -1 si absent. */
static int indiceDansTableau(void **tableau, int n, void *cible)
{
    int i;
    for (i = 0; i < n; i++) {
        if (tableau[i] == cible) {
            return i;
        }
    }
    return -1;
}

/* Recopie les elements d'une liste dans un tableau alloue (a liberer). */
static void **collecter(const Liste *liste, int *nombre)
{
    int n = (int)liste_taille(liste);
    void **tableau = NULL;
    Noeud *courant;
    int i = 0;

    *nombre = n;
    if (n == 0) {
        return NULL;
    }
    tableau = (void **)memoire_allouer(sizeof(void *) * (size_t)n);
    for (courant = liste->tete; courant != NULL; courant = courant->suivant) {
        tableau[i++] = courant->element;
    }
    return tableau;
}

static int xml_enregistrer(Persistance *self, const char *chemin,
                           const Depot *depot, const Graphe *graphe)
{
    FILE *fichier;
    void **realisateurs;
    void **acteurs;
    int nReal, nAct, i;
    Noeud *courant;
    char dateIso[32];

    (void)self;
    fichier = fopen(chemin, "w");
    if (fichier == NULL) {
        return 0;
    }

    realisateurs = collecter(depot_realisateurs(depot), &nReal);
    acteurs      = collecter(depot_acteurs(depot), &nAct);

    fprintf(fichier, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(fichier, "<cinematheque>\n");

    /* Realisateurs. */
    fprintf(fichier, "  <realisateurs>\n");
    for (i = 0; i < nReal; i++) {
        Personne *p = (Personne *)realisateurs[i];
        date_formaterIso(p->dateNaissance, dateIso, sizeof dateIso);
        fprintf(fichier,
                "    <realisateur id=\"r%d\" nom=\"%s\" prenom=\"%s\" naissance=\"%s\" nationalite=\"%s\"/>\n",
                i + 1, p->nom, p->prenom, dateIso, p->nationalite);
    }
    fprintf(fichier, "  </realisateurs>\n");

    /* Acteurs. */
    fprintf(fichier, "  <acteurs>\n");
    for (i = 0; i < nAct; i++) {
        Personne *p = (Personne *)acteurs[i];
        date_formaterIso(p->dateNaissance, dateIso, sizeof dateIso);
        fprintf(fichier,
                "    <acteur id=\"a%d\" nom=\"%s\" prenom=\"%s\" naissance=\"%s\" nationalite=\"%s\"/>\n",
                i + 1, p->nom, p->prenom, dateIso, p->nationalite);
    }
    fprintf(fichier, "  </acteurs>\n");

    /* Films (references par identifiants). */
    fprintf(fichier, "  <films>\n");
    for (courant = depot_films(depot)->tete; courant != NULL; courant = courant->suivant) {
        Film *film = (Film *)courant->element;
        int idxReal = indiceDansTableau(realisateurs, nReal, film->realisateur);
        char refActeurs[128];
        int j;

        refActeurs[0] = '\0';
        for (j = 0; j < film->nbActeurs; j++) {
            int idxAct = indiceDansTableau(acteurs, nAct, film->acteurs[j]);
            char fragment[16];
            snprintf(fragment, sizeof fragment, "%sa%d",
                     (j == 0) ? "" : ",", idxAct + 1);
            strncat(refActeurs, fragment, sizeof refActeurs - strlen(refActeurs) - 1);
        }

        fprintf(fichier,
                "    <film titre=\"%s\" annee=\"%d\" duree=\"%d\" genre=\"%s\" realisateur=\"r%d\" acteurs=\"%s\"/>\n",
                film->titre, film->annee, film->dureeMinutes,
                genre_versChaine(film->genre), idxReal + 1, refActeurs);
    }
    fprintf(fichier, "  </films>\n");

    /* Cinemas. */
    fprintf(fichier, "  <cinemas>\n");
    for (courant = graphe->cinemas->tete; courant != NULL; courant = courant->suivant) {
        Cinema *cinema = (Cinema *)courant->element;
        fprintf(fichier, "    <cinema id=\"%d\" nom=\"%s\" adresse=\"%s\"/>\n",
                cinema->id, cinema->nom, cinema->adresse);
    }
    fprintf(fichier, "  </cinemas>\n");

    /* Liaisons. */
    fprintf(fichier, "  <liaisons>\n");
    for (courant = graphe->liaisons->tete; courant != NULL; courant = courant->suivant) {
        Liaison *liaison = (Liaison *)courant->element;
        fprintf(fichier, "    <liaison de=\"%d\" vers=\"%d\" temps=\"%.2f\"/>\n",
                liaison->idA, liaison->idB, liaison->tempsMoyenMinutes);
    }
    fprintf(fichier, "  </liaisons>\n");

    fprintf(fichier, "</cinematheque>\n");

    free(realisateurs);
    free(acteurs);
    fclose(fichier);
    return 1;
}

/* ===================================================================== */
/*  Lecture                                                              */
/* ===================================================================== */

static int xml_charger(Persistance *self, const char *chemin,
                       Depot *depot, Graphe *graphe)
{
    FILE *fichier;
    char ligne[1024];
    TableAssoc mapReal;
    TableAssoc mapAct;

    (void)self;
    fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return 0;
    }
    table_initialiser(&mapReal);
    table_initialiser(&mapAct);

    while (fgets(ligne, sizeof ligne, fichier) != NULL) {

        if (strstr(ligne, "<realisateur ") != NULL) {
            char id[64], nom[128], prenom[128], naissance[32], nationalite[64];
            Date date;
            Realisateur *r;
            if (lireAttribut(ligne, "id", id, sizeof id) &&
                lireAttribut(ligne, "nom", nom, sizeof nom) &&
                lireAttribut(ligne, "prenom", prenom, sizeof prenom) &&
                lireAttribut(ligne, "naissance", naissance, sizeof naissance) &&
                lireAttribut(ligne, "nationalite", nationalite, sizeof nationalite)) {
                date_lireIso(naissance, &date);
                r = realisateur_creer(nom, prenom, date, nationalite);
                depot_ajouterRealisateur(depot, r);
                table_ajouter(&mapReal, id, r);
            }

        } else if (strstr(ligne, "<acteur ") != NULL) {
            char id[64], nom[128], prenom[128], naissance[32], nationalite[64];
            Date date;
            Acteur *a;
            if (lireAttribut(ligne, "id", id, sizeof id) &&
                lireAttribut(ligne, "nom", nom, sizeof nom) &&
                lireAttribut(ligne, "prenom", prenom, sizeof prenom) &&
                lireAttribut(ligne, "naissance", naissance, sizeof naissance) &&
                lireAttribut(ligne, "nationalite", nationalite, sizeof nationalite)) {
                date_lireIso(naissance, &date);
                a = acteur_creer(nom, prenom, date, nationalite);
                depot_ajouterActeur(depot, a);
                table_ajouter(&mapAct, id, a);
            }

        } else if (strstr(ligne, "<film ") != NULL) {
            char titre[256], annee[16], duree[16], genreTxt[32];
            char refReal[64], refActeurs[256];
            Realisateur *r;
            Film *film;
            if (lireAttribut(ligne, "titre", titre, sizeof titre) &&
                lireAttribut(ligne, "annee", annee, sizeof annee) &&
                lireAttribut(ligne, "duree", duree, sizeof duree) &&
                lireAttribut(ligne, "genre", genreTxt, sizeof genreTxt) &&
                lireAttribut(ligne, "realisateur", refReal, sizeof refReal)) {

                r = (Realisateur *)table_obtenir(&mapReal, refReal);
                film = film_creer(titre, atoi(annee), r, atoi(duree),
                                  genre_depuisChaine(genreTxt));

                if (lireAttribut(ligne, "acteurs", refActeurs, sizeof refActeurs)) {
                    char *jeton = strtok(refActeurs, ",");
                    while (jeton != NULL) {
                        Acteur *a = (Acteur *)table_obtenir(&mapAct, jeton);
                        if (a != NULL) {
                            film_ajouterActeur(film, a);
                        }
                        jeton = strtok(NULL, ",");
                    }
                }
                depot_ajouterFilm(depot, film);
            }

        } else if (strstr(ligne, "<cinema ") != NULL) {
            char id[16], nom[128], adresse[256];
            if (lireAttribut(ligne, "id", id, sizeof id) &&
                lireAttribut(ligne, "nom", nom, sizeof nom) &&
                lireAttribut(ligne, "adresse", adresse, sizeof adresse)) {
                graphe_ajouterCinema(graphe, cinema_creer(atoi(id), nom, adresse));
            }

        } else if (strstr(ligne, "<liaison ") != NULL) {
            char de[16], vers[16], temps[32];
            if (lireAttribut(ligne, "de", de, sizeof de) &&
                lireAttribut(ligne, "vers", vers, sizeof vers) &&
                lireAttribut(ligne, "temps", temps, sizeof temps)) {
                graphe_ajouterLiaison(graphe, atoi(de), atoi(vers), atof(temps));
            }
        }
    }

    table_liberer(&mapReal);
    table_liberer(&mapAct);
    fclose(fichier);
    return 1;
}

static void xml_detruire(Persistance *self)
{
    free(self);
}

static const MethodesPersistance METHODES_XML = {
    xml_charger,
    xml_enregistrer,
    xml_detruire
};

Persistance *persistance_xml_creer(void)
{
    Persistance *persistance = (Persistance *)memoire_allouer(sizeof(Persistance));
    persistance->methodes = &METHODES_XML;
    return persistance;
}