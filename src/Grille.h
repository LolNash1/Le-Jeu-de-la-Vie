#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"

class Grille {
private:
    int ligne;
    int colonne;

    std::vector<cellule> cellules;
public:
    Grille(int ligne, int colonne);

    virtual ~Grille();

    cellule& getCellule(int ligne, int colonne);
    const cellule& getCellule(int ligne, int colonne) const;

    int getLigne() const;
    int getColonne() const;

    virtual void computerVoisinesVivante(int ligne, int colonne) = 0;);

    bool estEgale(const Grille& autre) const;
};

#endif