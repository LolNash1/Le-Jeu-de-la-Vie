#include "Cellule.h"
#include "EtatMort.h"

// Les cellules partagent les mêmes objets d'état.
Cellule::Cellule()
    : etat(&EtatMort::instance())
{}

// La cellule demande à son objet d'état si elle est vivante.
bool Cellule::estVivante() const
{
    return etat->estVivante();
}

// *etat donne accès à l'objet dont on a gardé l'adresse.
EtatCellule& Cellule::getEtat()
{
    return *etat;
}

void Cellule::setEtat(EtatCellule& nouvelEtat)
{
    // La cellule garde l'adresse de l'état partagé.
    etat = &nouvelEtat;
}
