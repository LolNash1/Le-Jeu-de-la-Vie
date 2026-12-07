#ifndef GRILLEBORNEE_H
#define GRILLEBORNEE_H

#include "Grille.h"

class GrilleBornee : public Grille {
public:
    GrilleBornee(int lignes, int colonnes);
    virtual ~GrilleBornee();

    // Définit enfin la méthode abstraite de Grille.
    int compterVoisinesVivantes(int l, int c) const;
};

#endif
