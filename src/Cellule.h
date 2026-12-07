#pragma once

#include "EtatCellule.h"

class Cellule {
private:
    EtatCellule* etat;

public:
    Cellule();

    bool estVivante() const;
    EtatCellule& getEtat();
    void setEtat(EtatCellule& nouvelEtat);
};