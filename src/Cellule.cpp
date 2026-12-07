#include "Cellule.h"
#include "EtatMort.h"

// Les cellules partagent les mêmes objets d'état.
Cellule::Cellule()
    : etat(&EtatMort::instance()) {
}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

EtatCellule& Cellule::getEtat() {
    return *etat;
}

void Cellule::setEtat(EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
}