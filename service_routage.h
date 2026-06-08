#ifndef SERVICE_ROUTAGE_H
#define SERVICE_ROUTAGE_H

#include "cinema.h"

/*
 * SERVICE DE ROUTAGE
 * ------------------
 * Probleme : optimiser les trajets de livraison entre cinemas. On modelise le
 * reseau par un graphe pondere (temps moyen de trajet = metrique). On calcule
 * alors les plus courts chemins, exactement comme un protocole de routage IP :
 *
 *   - DIJKSTRA  : approche "etat de liens" (link-state), comme OSPF. Chaque
 *                 noeud connait toute la topologie et applique Dijkstra (SPF).
 *   - BELLMAN-FORD : approche "vecteur de distance" (distance-vector), comme
 *                 RIP. On relaxe iterativement les aretes.
 *
 * Les deux algorithmes sont des STRATEGIES interchangeables (pattern Strategy)
 * derriere une meme interface : on peut basculer de l'un a l'autre a chaud.
 */

/* Resultat d'un calcul de plus courts chemins depuis un cinema de depart. */
typedef struct {
    int     nbNoeuds;
    int    *idParIndex;     /* index logique -> id de cinema */
    double *distances;      /* distance (minutes) depuis le depart, par index */
    int    *predecesseurs;  /* index du predecesseur sur le plus court chemin, -1 sinon */
    int     indexDepart;
} ResultatRoutage;

void resultat_routage_detruire(ResultatRoutage *resultat);
/* Index logique correspondant a un id de cinema, ou -1 s'il est absent. */
int  resultat_routage_indexDeId(const ResultatRoutage *resultat, int id);

/* --- Strategie : algorithme de routage --- */

typedef struct AlgorithmeRoutage AlgorithmeRoutage;

typedef struct {
    const char       *(*nom)(void);
    ResultatRoutage  *(*calculer)(const Graphe *graphe, int idDepart);
} MethodesAlgorithme;

struct AlgorithmeRoutage {
    const MethodesAlgorithme *methodes;
};

/* Strategies disponibles (instances uniques). */
AlgorithmeRoutage *algorithme_dijkstra(void);      /* esprit OSPF  */
AlgorithmeRoutage *algorithme_bellman_ford(void);  /* esprit RIP   */

const char *algorithme_nom(const AlgorithmeRoutage *algorithme);

/* --- Service --- */

typedef struct ServiceRoutage ServiceRoutage;

ServiceRoutage *service_routage_creer(Graphe *graphe, AlgorithmeRoutage *algorithme);
void            service_routage_detruire(ServiceRoutage *service);

/* Change la strategie de routage a chaud. */
void service_routage_changerAlgorithme(ServiceRoutage *service,
                                       AlgorithmeRoutage *algorithme);
const AlgorithmeRoutage *service_routage_algorithme(const ServiceRoutage *service);
const Graphe *service_routage_graphe(const ServiceRoutage *service);

/* Affiche le plus court chemin entre deux cinemas (par id). */
void service_routage_afficherChemin(const ServiceRoutage *service,
                                    int idDepart, int idArrivee);

/*
 * Affiche la "table de routage" depuis un cinema : pour chaque destination,
 * le cout total et le prochain saut (exactement la sortie d'un protocole de
 * routage RIP/OSPF).
 */
void service_routage_afficherTable(const ServiceRoutage *service, int idDepart);

/*
 * Bonus : propose une tournee de livraison passant par TOUS les cinemas
 * (heuristique du plus proche voisin), en s'appuyant sur les plus courts
 * chemins. Affiche l'ordre de visite et le temps total estime.
 */
void service_routage_tourneeLivraison(const ServiceRoutage *service, int idDepart);

/*
 * Variantes renvoyant le resultat sous forme de texte (chaine allouee, a
 * liberer par l'appelant). Permettent a l'interface graphique de reutiliser
 * exactement la meme logique que la console, sans duplication.
 */
char *service_routage_cheminTexte(const ServiceRoutage *service,
                                  int idDepart, int idArrivee);
char *service_routage_tableTexte(const ServiceRoutage *service, int idDepart);
char *service_routage_tourneeTexte(const ServiceRoutage *service, int idDepart);

#endif /* SERVICE_ROUTAGE_H */