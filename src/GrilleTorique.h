#ifndef GRILLETORIQUE_H
#define GRILLETORIQUE_H

#include "Grille.h"

class GrilleTorique : public Grille
{
public:
    GrilleTorique(int lignes, int colonnes);
    int compterVoisinesVivantes(int ligne, int colonne) const override;
};

#endif
