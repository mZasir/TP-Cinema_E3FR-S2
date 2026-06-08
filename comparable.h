#ifndef COMPARABLE_H
#define COMPARABLE_H

/*
 * Interface de capacite "Comparable".
 *
 * Realisee de maniere idiomatique en C par un "objet fonction" (function
 * object) : une fonction de comparaison qui renvoie un entier negatif, nul ou
 * positif selon que a < b, a == b ou a > b (meme convention que qsort).
 *
 * Les services generiques (liste chainee : recherche, tri) recoivent un
 * Comparateur en parametre : ils restent ainsi ouverts a l'extension sans
 * modification (principe Ouvert/Ferme).
 */
typedef int (*Comparateur)(const void *a, const void *b);

#endif /* COMPARABLE_H */