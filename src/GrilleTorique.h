#ifndef GRILLETORIQUE_H
#define GRILLETORIQUE_H

#include "Grille.h"

class GrilleTorique : public Grille {
public:
    GrilleTorique(int lignes, int colonnes);
    virtual ~GrilleTorique();

    // Même signature que dans GrilleBornee, mais calcul différent (voir le .cpp).
    int compterVoisinesVivantes(int l, int c) const;
};

#endif
