#ifndef REGLE_H
#define REGLE_H

#include "EtatCellule.h"

class Regle {
public:
    Regle();
    virtual ~Regle() = default;

    virtual EtatCellule& prochainEtat(EtatCellule& etatActuel,
        int nbVoisinsVivants) = 0;
};

#endif
