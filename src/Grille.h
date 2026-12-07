#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"

class Grille
{
private:
    int lignes;
    int colonnes;
    std::vector<std::vector<Cellule>> cellules;

public:
    Grille(int lignes, int colonnes);
    virtual ~Grille();

    Cellule& getCellule(int ligne, int colonne);
    const Cellule& getCellule(int ligne, int colonne) const;

    int getLignes() const;
    int getColonnes() const;

    virtual int compterVoisinesVivantes(int ligne, int colonne) const = 0;
    bool estEgale(const Grille& autre) const;
};

#endif
