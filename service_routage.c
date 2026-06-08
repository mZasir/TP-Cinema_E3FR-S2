#include "service_routage.h"
#include "util.h"
#include <stdlib.h>
#include <stdio.h>
#include <float.h>

#define INFINI DBL_MAX

/* ===================================================================== */
/*  Outils internes partages par les deux strategies                     */
/* ===================================================================== */

/*
 * Construit la table index -> id a partir de la liste des cinemas.
 * Renvoie le nombre de cinemas ; alloue *idParIndex (a liberer par l'appelant).
 */
static int construireIndex(const Graphe *graphe, int **idParIndex)
{
    int n = (int)graphe_nombreCinemas(graphe);
    int *table;
    Noeud *courant;
    int i = 0;

    if (n == 0) {
        *idParIndex = NULL;
        return 0;
    }
    table = (int *)memoire_allouer(sizeof(int) * (size_t)n);
    for (courant = graphe->cinemas->tete; courant != NULL; courant = courant->suivant) {
        Cinema *cinema = (Cinema *)courant->element;
        table[i++] = cinema->id;
    }
    *idParIndex = table;
    return n;
}

/* Index logique d'un id de cinema dans la table, ou -1. */
static int indexDeId(const int *idParIndex, int n, int id)
{
    int i;
    for (i = 0; i < n; i++) {
        if (idParIndex[i] == id) {
            return i;
        }
    }
    return -1;
}

/*
 * Construit la matrice d'adjacence (n*n) des temps de trajet. Les liaisons
 * etant non orientees, on remplit (i,j) et (j,i). En cas de liaisons
 * multiples, on conserve le minimum. Diagonale = 0, sinon INFINI.
 */
static double *construireMatrice(const Graphe *graphe, const int *idParIndex, int n)
{
    double *matrice = (double *)memoire_allouer(sizeof(double) * (size_t)n * (size_t)n);
    Noeud *courant;
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrice[i * n + j] = (i == j) ? 0.0 : INFINI;
        }
    }
    for (courant = graphe->liaisons->tete; courant != NULL; courant = courant->suivant) {
        Liaison *liaison = (Liaison *)courant->element;
        int a = indexDeId(idParIndex, n, liaison->idA);
        int b = indexDeId(idParIndex, n, liaison->idB);
        if (a >= 0 && b >= 0) {
            if (liaison->tempsMoyenMinutes < matrice[a * n + b]) {
                matrice[a * n + b] = liaison->tempsMoyenMinutes;
                matrice[b * n + a] = liaison->tempsMoyenMinutes;
            }
        }
    }
    return matrice;
}

/* Alloue un ResultatRoutage initialise (distances INFINI, predecesseurs -1). */
static ResultatRoutage *resultatVierge(const int *idParIndex, int n, int indexDepart)
{
    ResultatRoutage *r = (ResultatRoutage *)memoire_allouer(sizeof(ResultatRoutage));
    int i;
    r->nbNoeuds = n;
    r->indexDepart = indexDepart;
    r->idParIndex   = (int *)memoire_allouer(sizeof(int) * (size_t)n);
    r->distances    = (double *)memoire_allouer(sizeof(double) * (size_t)n);
    r->predecesseurs= (int *)memoire_allouer(sizeof(int) * (size_t)n);
    for (i = 0; i < n; i++) {
        r->idParIndex[i] = idParIndex[i];
        r->distances[i] = INFINI;
        r->predecesseurs[i] = -1;
    }
    if (indexDepart >= 0 && indexDepart < n) {
        r->distances[indexDepart] = 0.0;
    }
    return r;
}

void resultat_routage_detruire(ResultatRoutage *resultat)
{
    if (resultat == NULL) {
        return;
    }
    free(resultat->idParIndex);
    free(resultat->distances);
    free(resultat->predecesseurs);
    free(resultat);
}

int resultat_routage_indexDeId(const ResultatRoutage *resultat, int id)
{
    return indexDeId(resultat->idParIndex, resultat->nbNoeuds, id);
}

/* ===================================================================== */
/*  Strategie 1 : DIJKSTRA  (esprit OSPF / link-state, SPF)              */
/* ===================================================================== */

static ResultatRoutage *dijkstra_calculer(const Graphe *graphe, int idDepart)
{
    int *idParIndex;
    int n = construireIndex(graphe, &idParIndex);
    int depart, i, iteration;
    double *matrice;
    int *visite;
    ResultatRoutage *resultat;

    if (n == 0) {
        return resultatVierge(idParIndex, 0, -1);
    }
    depart = indexDeId(idParIndex, n, idDepart);
    matrice = construireMatrice(graphe, idParIndex, n);
    resultat = resultatVierge(idParIndex, n, depart);
    visite = (int *)memoire_allouer(sizeof(int) * (size_t)n);
    for (i = 0; i < n; i++) {
        visite[i] = 0;
    }

    if (depart >= 0) {
        for (iteration = 0; iteration < n; iteration++) {
            /* Selection du noeud non visite de distance minimale. */
            int u = -1;
            double meilleure = INFINI;
            for (i = 0; i < n; i++) {
                if (!visite[i] && resultat->distances[i] < meilleure) {
                    meilleure = resultat->distances[i];
                    u = i;
                }
            }
            if (u == -1) {
                break;  /* le reste est inaccessible */
            }
            visite[u] = 1;
            /* Relachement des voisins de u. */
            for (i = 0; i < n; i++) {
                double poids = matrice[u * n + i];
                if (!visite[i] && poids < INFINI &&
                    resultat->distances[u] + poids < resultat->distances[i]) {
                    resultat->distances[i] = resultat->distances[u] + poids;
                    resultat->predecesseurs[i] = u;
                }
            }
        }
    }

    free(visite);
    free(matrice);
    free(idParIndex);
    return resultat;
}

static const char *dijkstra_nom(void)
{
    return "Dijkstra (etat de liens, esprit OSPF)";
}

static const MethodesAlgorithme METHODES_DIJKSTRA = {
    dijkstra_nom,
    dijkstra_calculer
};

static AlgorithmeRoutage ALGO_DIJKSTRA = { &METHODES_DIJKSTRA };

AlgorithmeRoutage *algorithme_dijkstra(void)
{
    return &ALGO_DIJKSTRA;
}

/* ===================================================================== */
/*  Strategie 2 : BELLMAN-FORD  (esprit RIP / distance-vector)           */
/* ===================================================================== */

static ResultatRoutage *bellmanFord_calculer(const Graphe *graphe, int idDepart)
{
    int *idParIndex;
    int n = construireIndex(graphe, &idParIndex);
    int depart, i, j, iteration;
    double *matrice;
    ResultatRoutage *resultat;

    if (n == 0) {
        return resultatVierge(idParIndex, 0, -1);
    }
    depart = indexDeId(idParIndex, n, idDepart);
    matrice = construireMatrice(graphe, idParIndex, n);
    resultat = resultatVierge(idParIndex, n, depart);

    if (depart >= 0) {
        /* n-1 tours de relachement de toutes les aretes (echanges de vecteurs). */
        for (iteration = 0; iteration < n - 1; iteration++) {
            int changement = 0;
            for (i = 0; i < n; i++) {
                if (resultat->distances[i] == INFINI) {
                    continue;
                }
                for (j = 0; j < n; j++) {
                    double poids = matrice[i * n + j];
                    if (poids < INFINI &&
                        resultat->distances[i] + poids < resultat->distances[j]) {
                        resultat->distances[j] = resultat->distances[i] + poids;
                        resultat->predecesseurs[j] = i;
                        changement = 1;
                    }
                }
            }
            if (!changement) {
                break;  /* convergence atteinte avant n-1 tours */
            }
        }
    }

    free(matrice);
    free(idParIndex);
    return resultat;
}

static const char *bellmanFord_nom(void)
{
    return "Bellman-Ford (vecteur de distance, esprit RIP)";
}

static const MethodesAlgorithme METHODES_BELLMAN_FORD = {
    bellmanFord_nom,
    bellmanFord_calculer
};

static AlgorithmeRoutage ALGO_BELLMAN_FORD = { &METHODES_BELLMAN_FORD };

AlgorithmeRoutage *algorithme_bellman_ford(void)
{
    return &ALGO_BELLMAN_FORD;
}

const char *algorithme_nom(const AlgorithmeRoutage *algorithme)
{
    return algorithme->methodes->nom();
}

/* ===================================================================== */
/*  Service de routage (contexte du Strategy)                            */
/* ===================================================================== */

struct ServiceRoutage {
    Graphe            *graphe;       /* reference (non possedee) */
    AlgorithmeRoutage *algorithme;   /* strategie courante */
};

ServiceRoutage *service_routage_creer(Graphe *graphe, AlgorithmeRoutage *algorithme)
{
    ServiceRoutage *service = (ServiceRoutage *)memoire_allouer(sizeof(ServiceRoutage));
    service->graphe = graphe;
    service->algorithme = algorithme;
    return service;
}

void service_routage_detruire(ServiceRoutage *service)
{
    free(service);  /* ne detruit pas le graphe (propriete externe) */
}

void service_routage_changerAlgorithme(ServiceRoutage *service,
                                       AlgorithmeRoutage *algorithme)
{
    service->algorithme = algorithme;
}

const AlgorithmeRoutage *service_routage_algorithme(const ServiceRoutage *service)
{
    return service->algorithme;
}

const Graphe *service_routage_graphe(const ServiceRoutage *service)
{
    return service->graphe;
}

/* Nom lisible d'un cinema a partir de son index (pour l'affichage). */
static const char *nomCinemaIndex(const ServiceRoutage *service,
                                  const ResultatRoutage *r, int index)
{
    Cinema *cinema = graphe_trouverCinema(service->graphe, r->idParIndex[index]);
    return (cinema != NULL) ? cinema->nom : "?";
}

void service_routage_afficherChemin(const ServiceRoutage *service,
                                    int idDepart, int idArrivee)
{
    char *texte = service_routage_cheminTexte(service, idDepart, idArrivee);
    fputs(texte, stdout);
    free(texte);
}

char *service_routage_cheminTexte(const ServiceRoutage *service,
                                  int idDepart, int idArrivee)
{
    ResultatRoutage *r = service->algorithme->methodes->calculer(service->graphe, idDepart);
    int arrivee = resultat_routage_indexDeId(r, idArrivee);
    int depart  = resultat_routage_indexDeId(r, idDepart);
    int chemin[256];
    int longueur = 0;
    int i;
    ChaineDyn texte;
    char *resultat;

    chainedyn_initialiser(&texte);
    chainedyn_ajouterFormat(&texte, "Algorithme : %s\n", algorithme_nom(service->algorithme));

    if (depart < 0 || arrivee < 0) {
        chainedyn_ajouter(&texte, "Cinema de depart ou d'arrivee inconnu.\n");
    } else if (r->distances[arrivee] == INFINI) {
        chainedyn_ajouter(&texte, "Aucun trajet ne relie ces deux cinemas.\n");
    } else {
        for (i = arrivee; i != -1 && longueur < 256; i = r->predecesseurs[i]) {
            chemin[longueur++] = i;
        }
        chainedyn_ajouter(&texte, "Meilleur trajet : ");
        for (i = longueur - 1; i >= 0; i--) {
            chainedyn_ajouter(&texte, nomCinemaIndex(service, r, chemin[i]));
            if (i > 0) {
                chainedyn_ajouter(&texte, " -> ");
            }
        }
        chainedyn_ajouterFormat(&texte, "\nTemps total estime : %.1f min\n",
                                r->distances[arrivee]);
    }

    resultat = chaine_dupliquer(chainedyn_texte(&texte));
    chainedyn_liberer(&texte);
    resultat_routage_detruire(r);
    return resultat;
}

void service_routage_afficherTable(const ServiceRoutage *service, int idDepart)
{
    char *texte = service_routage_tableTexte(service, idDepart);
    fputs(texte, stdout);
    free(texte);
}

char *service_routage_tableTexte(const ServiceRoutage *service, int idDepart)
{
    ResultatRoutage *r = service->algorithme->methodes->calculer(service->graphe, idDepart);
    int depart = resultat_routage_indexDeId(r, idDepart);
    int i;
    ChaineDyn texte;
    char *resultat;

    chainedyn_initialiser(&texte);
    chainedyn_ajouterFormat(&texte, "Algorithme : %s\n", algorithme_nom(service->algorithme));

    if (depart < 0) {
        chainedyn_ajouter(&texte, "Cinema de depart inconnu.\n");
    } else {
        chainedyn_ajouterFormat(&texte, "Table de routage depuis %s :\n",
                                nomCinemaIndex(service, r, depart));
        chainedyn_ajouterFormat(&texte, "%-28s %-12s %s\n",
                                "Destination", "Cout (min)", "Prochain saut");
        chainedyn_ajouter(&texte,
                          "--------------------------------------------------------------\n");
        for (i = 0; i < r->nbNoeuds; i++) {
            const char *destination = nomCinemaIndex(service, r, i);
            if (i == depart) {
                chainedyn_ajouterFormat(&texte, "%-28s %-12s %s\n", destination, "0.0", "(local)");
            } else if (r->distances[i] == INFINI) {
                chainedyn_ajouterFormat(&texte, "%-28s %-12s %s\n",
                                        destination, "infini", "inaccessible");
            } else {
                int saut = i;
                while (r->predecesseurs[saut] != depart && r->predecesseurs[saut] != -1) {
                    saut = r->predecesseurs[saut];
                }
                chainedyn_ajouterFormat(&texte, "%-28s %-12.1f %s\n",
                                        destination, r->distances[i],
                                        nomCinemaIndex(service, r, saut));
            }
        }
    }

    resultat = chaine_dupliquer(chainedyn_texte(&texte));
    chainedyn_liberer(&texte);
    resultat_routage_detruire(r);
    return resultat;
}

void service_routage_tourneeLivraison(const ServiceRoutage *service, int idDepart)
{
    char *texte = service_routage_tourneeTexte(service, idDepart);
    fputs(texte, stdout);
    free(texte);
}

char *service_routage_tourneeTexte(const ServiceRoutage *service, int idDepart)
{
    int *idParIndex;
    int n = construireIndex(service->graphe, &idParIndex);
    int *visite;
    int courantId = idDepart;
    int restants;
    double total = 0.0;
    int depart;
    ChaineDyn texte;
    char *resultat;

    chainedyn_initialiser(&texte);
    chainedyn_ajouterFormat(&texte, "Algorithme : %s\n", algorithme_nom(service->algorithme));

    if (n == 0) {
        chainedyn_ajouter(&texte, "Aucun cinema.\n");
        free(idParIndex);
        resultat = chaine_dupliquer(chainedyn_texte(&texte));
        chainedyn_liberer(&texte);
        return resultat;
    }
    depart = indexDeId(idParIndex, n, idDepart);
    if (depart < 0) {
        chainedyn_ajouter(&texte, "Cinema de depart inconnu.\n");
        free(idParIndex);
        resultat = chaine_dupliquer(chainedyn_texte(&texte));
        chainedyn_liberer(&texte);
        return resultat;
    }

    visite = (int *)memoire_allouer(sizeof(int) * (size_t)n);
    {
        int k;
        for (k = 0; k < n; k++) {
            visite[k] = 0;
        }
    }
    visite[depart] = 1;
    restants = n - 1;

    chainedyn_ajouter(&texte, "Tournee de livraison (heuristique du plus proche voisin) :\n");
    {
        Cinema *c = graphe_trouverCinema(service->graphe, courantId);
        chainedyn_ajouterFormat(&texte, "  Depart : %s\n", (c != NULL) ? c->nom : "?");
    }

    while (restants > 0) {
        ResultatRoutage *r = service->algorithme->methodes->calculer(service->graphe, courantId);
        int meilleur = -1;
        double meilleureDistance = INFINI;
        int i;
        for (i = 0; i < n; i++) {
            if (!visite[i] && r->distances[i] < meilleureDistance) {
                meilleureDistance = r->distances[i];
                meilleur = i;
            }
        }
        if (meilleur == -1) {
            chainedyn_ajouter(&texte, "  (cinemas restants inaccessibles, tournee interrompue)\n");
            resultat_routage_detruire(r);
            break;
        }
        {
            Cinema *c = graphe_trouverCinema(service->graphe, r->idParIndex[meilleur]);
            chainedyn_ajouterFormat(&texte, "  -> %s (+%.1f min)\n",
                                    (c != NULL) ? c->nom : "?", meilleureDistance);
        }
        total += meilleureDistance;
        visite[meilleur] = 1;
        courantId = r->idParIndex[meilleur];
        restants--;
        resultat_routage_detruire(r);
    }

    chainedyn_ajouterFormat(&texte, "Temps total de la tournee : %.1f min\n", total);
    free(visite);
    free(idParIndex);

    resultat = chaine_dupliquer(chainedyn_texte(&texte));
    chainedyn_liberer(&texte);
    return resultat;
}