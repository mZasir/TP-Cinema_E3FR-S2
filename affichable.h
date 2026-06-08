#ifndef AFFICHABLE_H
#define AFFICHABLE_H

/*
 * Interface de capacite "Affichable" (Displayable).
 *
 * En C il n'existe pas de mot-cle "interface". On la simule par une table de
 * methodes virtuelles (vtable). Tout type qui souhaite etre Affichable place
 * un pointeur "Affichable" comme PREMIER champ de sa structure : le sous-typage
 * fonctionne alors par transtypage du pointeur (un Personne* est aussi un
 * Affichable*).
 *
 * C'est ce mecanisme qui rend l'affichage POLYMORPHE : un acteur et un
 * realisateur partagent la meme base mais fournissent une implementation
 * differente de afficher() ("Fiche ACTEUR" vs "Fiche REALISATEUR").
 */
typedef struct Affichable Affichable;

typedef struct {
    void (*afficher)(const Affichable *element);
} InterfaceAffichable;

struct Affichable {
    const InterfaceAffichable *methodes; /* table virtuelle */
};

/* Appel polymorphe : delegue a la methode concrete de l'objet. */
void affichable_afficher(const Affichable *element);

#endif /* AFFICHABLE_H */