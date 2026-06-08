#include "interface_utilisateur.h"
#include <stddef.h>

CodeSortieUI interface_utilisateur_demarrer(InterfaceUtilisateur *self, Application *app)
{
    return self->methodes->demarrer(self, app);
}

void interface_utilisateur_detruire(InterfaceUtilisateur *self)
{
    if (self != NULL) {
        self->methodes->detruire(self);
    }
}