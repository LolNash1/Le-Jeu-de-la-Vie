#include "EtatMort.h"

EtatMort::EtatMort()
{}
EtatMort::~EtatMort()
{}

bool EtatMort::estVivante() const
{
    return false;
}

EtatMort& EtatMort::instance()
{
    // Cet objet reste disponible pendant toute l'exécution du programme.
    static EtatMort etat;
    return etat;
}
