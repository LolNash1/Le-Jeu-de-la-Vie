#pragma once

#include "EtatCellule.h"

class EtatVivant : public EtatCellule {
private:
    EtatVivant();

public:
    ~EtatVivant() override;
    bool estVivante() const override;
    static EtatVivant& instance();
};
