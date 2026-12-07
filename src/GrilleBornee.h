#pragma once

#include "Grille.h"

class GrilleBornee : public Grille {
public:
    GrilleBornee(int lignes, int colonnes);
    int compterVoisinesVivantes(int ligne, int colonne) const override;
};
