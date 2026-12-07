#pragma once

#include "Regle.h"

class RegleConway : public Regle {
public:
    RegleConway();

    EtatCellule& prochainEtat(EtatCellule& etatActuel,
        int nbVoisinsVivants) override;
};