#ifndef ETATMORT_H
#define ETATMORT_H

#include "EtatCellule.h"

class EtatMort : public EtatCellule
{
private:
    EtatMort();

public:
    ~EtatMort() override;
    bool estVivante() const override;
    static EtatMort& instance();
};

#endif
