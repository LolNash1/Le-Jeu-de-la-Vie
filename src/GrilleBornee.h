#ifndef GRILLEBORNEE_H
#define GRILLEBORNEE_H

#include "Grille.h"

class GrilleBornee : public Grille {
public:
    GrilleBornee(int lignes, int colonnes);
    int compterVoisinesVivantes(int ligne, int colonne) const override;
};

#endif
