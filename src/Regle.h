#pragma once

#include "EtatCellule.h"

class Regle {
public:
    Regle();
    virtual ~Regle() = default;

    virtual EtatCellule& prochainEtat(EtatCellule& etatActuel, 
        int nbVoisinsVivants) = 0;
};