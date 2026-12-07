#include "EtatVivant.h"

EtatVivant::EtatVivant()
{}
EtatVivant::~EtatVivant()
{}

bool EtatVivant::estVivante() const
{
    return true;
}

EtatVivant& EtatVivant::instance()
{
    // static fait que toutes les cellules vivantes retrouvent le même objet.
    static EtatVivant etat;
    return etat;
}
