#include "EtatVivant.h"

EtatVivant::EtatVivant() {
}

EtatVivant::~EtatVivant() {
}

bool EtatVivant::estVivante() const {
    return true;
}

EtatVivant& EtatVivant::instance() {
    static EtatVivant etat;
    return etat;
}
