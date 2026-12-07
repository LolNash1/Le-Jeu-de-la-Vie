#pragma once

#include "Grille.h"

class GrilleTorique : public Grille {
public:
    GrilleTorique(int lignes, int colonnes);
    int compterVoisinesVivantes(int ligne, int colonne) const override;
};
