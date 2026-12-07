#ifndef REGLE_H
#define REGLE_H

#include "EtatCellule.h"

class Regle
{
public:
    Regle();
    virtual ~Regle() = default;

    // Toute règle reçoit l'état actuel et le nombre de voisines vivantes.
    virtual EtatCellule& prochainEtat(EtatCellule& etatActuel,
        int nbVoisinsVivants) = 0;
};

#endif
