#ifndef ETATVIVANT_H
#define ETATVIVANT_H

#include "EtatCellule.h"

class EtatVivant : public EtatCellule {
private:
    EtatVivant();

public:
    ~EtatVivant() override;
    bool estVivante() const override;
    static EtatVivant& instance();
};

#endif
