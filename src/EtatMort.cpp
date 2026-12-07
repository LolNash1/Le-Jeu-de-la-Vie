#include "EtatMort.h"

EtatMort::EtatMort() {
}

EtatMort::~EtatMort() {
}

bool EtatMort::estVivante() const {
    return false;
}

EtatMort& EtatMort::instance() {
    static EtatMort etat;
    return etat;
}
