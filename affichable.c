#include "affichable.h"
#include <stddef.h>

void affichable_afficher(const Affichable *element)
{
    if (element != NULL && element->methodes != NULL &&
        element->methodes->afficher != NULL) {
        element->methodes->afficher(element);
    }
}