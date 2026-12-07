#include "EtatMort.h"
#include <iostream>

EtatMort::EtatMort() {
    std::cout << "Construction de EtatMort (instance unique)" << std::endl;
}

EtatMort::~EtatMort() {
    std::cout << "Destruction de EtatMort" << std::endl;
}

// Un état "mort" n'est jamais vivant.
bool EtatMort::estVivante() const {
    return false;
}

const EtatMort& EtatMort::instance() {
    static EtatMort unique;   // créé une seule fois, au premier appel
    return unique;
}