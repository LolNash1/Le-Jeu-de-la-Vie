#ifndef ETATMORT_H
#define ETATMORT_H

#include "EtatCellule.h"

class EtatMort : public EtatCellule {
private:
    EtatMort();   // privé : on passe obligatoirement par instance()

public:
    virtual ~EtatMort();
    bool estVivante() const;                 // un état mort répond "faux"
    static const EtatMort& instance();       // l'unique EtatMort du programme
};

#endif