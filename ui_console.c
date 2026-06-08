#include "ui_console.h"
#include "util.h"
#include "film.h"
#include "realisateur.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* L'IHM console n'a pas d'etat propre : une instance statique suffit. */
typedef struct {
    InterfaceUtilisateur base;
} UiConsole;

/* ------------------------------------------------------------------ */
/*  Saisies robustes                                                  */
/* ------------------------------------------------------------------ */

static void lireChaine(const char *invite, char *tampon, size_t taille)
{
    printf("%s", invite);
    fflush(stdout);
    if (fgets(tampon, (int)taille, stdin) != NULL) {
        size_t n = strlen(tampon);
        if (n > 0 && tampon[n - 1] == '\n') {
            tampon[n - 1] = '\0';
        }
    } else {
        tampon[0] = '\0';
    }
}

static int lireEntier(const char *invite)
{
    char tampon[64];
    lireChaine(invite, tampon, sizeof tampon);
    return atoi(tampon);
}

/* ------------------------------------------------------------------ */
/*  Affichages d'aide a la selection                                  */
/* ------------------------------------------------------------------ */

static void listerCinemasAvecId(const Graphe *graphe)
{
    Noeud *courant;
    printf("Cinemas disponibles :\n");
    for (courant = graphe->cinemas->tete; courant != NULL; courant = courant->suivant) {
        Cinema *cinema = (Cinema *)courant->element;
        printf("  [%d] %s\n", cinema->id, cinema->nom);
    }
}

/* Renvoie le n-ieme realisateur (1-based) de la liste, ou NULL. */
static Realisateur *realisateurParIndex(const Liste *realisateurs, int index)
{
    Noeud *courant = realisateurs->tete;
    int i = 1;
    while (courant != NULL) {
        if (i == index) {
            return (Realisateur *)courant->element;
        }
        courant = courant->suivant;
        i++;
    }
    return NULL;
}

static void listerRealisateursAvecIndex(const Liste *realisateurs)
{
    Noeud *courant = realisateurs->tete;
    int i = 1;
    printf("Realisateurs :\n");
    while (courant != NULL) {
        Personne *p = (Personne *)courant->element;
        printf("  [%d] %s %s\n", i, p->prenom, p->nom);
        courant = courant->suivant;
        i++;
    }
}

/* ------------------------------------------------------------------ */
/*  Actions du menu                                                   */
/* ------------------------------------------------------------------ */

static void actionRechercherFilm(Application *app)
{
    char titre[256];
    Film *film;
    lireChaine("Titre du film a rechercher : ", titre, sizeof titre);
    film = service_film_rechercherParTitre(app->serviceFilm, titre);
    printf("\n");
    if (film != NULL) {
        printf("Film trouve :\n");
        film_afficher(film);
    } else {
        printf("Aucun film intitule \"%s\".\n", titre);
    }
}

static void actionFilmographie(Application *app)
{
    const Liste *realisateurs = service_film_realisateurs(app->serviceFilm);
    int index;
    Realisateur *realisateur;

    if (liste_taille(realisateurs) == 0) {
        printf("Aucun realisateur enregistre.\n");
        return;
    }
    listerRealisateursAvecIndex(realisateurs);
    index = lireEntier("Numero du realisateur : ");
    realisateur = realisateurParIndex(realisateurs, index);
    printf("\n");
    if (realisateur != NULL) {
        service_film_filmographieRealisateur(app->serviceFilm, realisateur);
    } else {
        printf("Numero invalide.\n");
    }
}

static void actionTrajet(Application *app)
{
    int depart, arrivee;
    listerCinemasAvecId(app->graphe);
    depart = lireEntier("Cinema de depart (id) : ");
    arrivee = lireEntier("Cinema d'arrivee (id) : ");
    printf("\n");
    service_routage_afficherChemin(app->serviceRoutage, depart, arrivee);
}

static void actionTable(Application *app)
{
    int depart;
    listerCinemasAvecId(app->graphe);
    depart = lireEntier("Cinema de depart (id) : ");
    printf("\n");
    service_routage_afficherTable(app->serviceRoutage, depart);
}

static void actionTournee(Application *app)
{
    int depart;
    listerCinemasAvecId(app->graphe);
    depart = lireEntier("Entrepot / cinema de depart (id) : ");
    printf("\n");
    service_routage_tourneeLivraison(app->serviceRoutage, depart);
}

static void actionChangerAlgorithme(Application *app)
{
    int choix;
    printf("Algorithme courant : %s\n", algorithme_nom(app->algorithmeCourant));
    printf("  1) Dijkstra  (etat de liens, esprit OSPF)\n");
    printf("  2) Bellman-Ford (vecteur de distance, esprit RIP)\n");
    choix = lireEntier("Votre choix : ");
    if (choix == 2) {
        app->algorithmeCourant = algorithme_bellman_ford();
    } else {
        app->algorithmeCourant = algorithme_dijkstra();
    }
    service_routage_changerAlgorithme(app->serviceRoutage, app->algorithmeCourant);
    printf("Algorithme selectionne : %s\n", algorithme_nom(app->algorithmeCourant));
}

static void actionEnregistrer(Application *app)
{
    if (application_enregistrer(app)) {
        printf("Donnees enregistrees dans \"%s\".\n", app->cheminDonnees);
    } else {
        printf("Echec de l'enregistrement.\n");
    }
}

static void actionRecharger(Application *app)
{
    if (application_recharger(app)) {
        printf("Donnees rechargees depuis \"%s\".\n", app->cheminDonnees);
    } else {
        printf("Fichier introuvable : jeu d'exemple recharge.\n");
    }
}

static void afficherMenu(const Application *app)
{
    printf("\n========== CineEsiee (console) ==========\n");
    printf("Algorithme de routage : %s\n", algorithme_nom(app->algorithmeCourant));
    printf("-----------------------------------------\n");
    printf(" 1. Lister les films\n");
    printf(" 2. Lister les realisateurs\n");
    printf(" 3. Lister les acteurs\n");
    printf(" 4. Rechercher un film par titre\n");
    printf(" 5. Filmographie d'un realisateur\n");
    printf(" 6. Routage : meilleur trajet entre deux cinemas\n");
    printf(" 7. Routage : table de routage depuis un cinema\n");
    printf(" 8. Routage : tournee de livraison (tous les cinemas)\n");
    printf(" 9. Changer d'algorithme de routage (OSPF / RIP)\n");
    printf("10. Enregistrer (XML)\n");
    printf("11. Recharger (XML)\n");
    printf("12. Basculer vers l'interface graphique\n");
    printf(" 0. Quitter\n");
}

/* ------------------------------------------------------------------ */
/*  Boucle principale                                                 */
/* ------------------------------------------------------------------ */

static CodeSortieUI uiConsole_demarrer(InterfaceUtilisateur *self, Application *app)
{
    (void)self;
    for (;;) {
        int choix;
        afficherMenu(app);
        choix = lireEntier("Votre choix : ");
        printf("\n");
        switch (choix) {
            case 1:  service_film_listerFilms(app->serviceFilm);        break;
            case 2:  service_film_listerRealisateurs(app->serviceFilm); break;
            case 3:  service_film_listerActeurs(app->serviceFilm);      break;
            case 4:  actionRechercherFilm(app);                         break;
            case 5:  actionFilmographie(app);                           break;
            case 6:  actionTrajet(app);                                 break;
            case 7:  actionTable(app);                                  break;
            case 8:  actionTournee(app);                                break;
            case 9:  actionChangerAlgorithme(app);                      break;
            case 10: actionEnregistrer(app);                            break;
            case 11: actionRecharger(app);                              break;
            case 12: return UI_BASCULER;
            case 0:  return UI_QUITTER;
            default: printf("Choix invalide.\n");                       break;
        }
    }
}

static void uiConsole_detruire(InterfaceUtilisateur *self)
{
    free(self);
}

static const MethodesInterfaceUtilisateur METHODES_UI_CONSOLE = {
    uiConsole_demarrer,
    uiConsole_detruire
};

InterfaceUtilisateur *ui_console_creer(void)
{
    UiConsole *ui = (UiConsole *)memoire_allouer(sizeof(UiConsole));
    ui->base.methodes = &METHODES_UI_CONSOLE;
    return (InterfaceUtilisateur *)ui;
}