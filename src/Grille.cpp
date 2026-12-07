#include "Grille.h"

#include <stdexcept>

Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes) {
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives.");
    }

    // Chaque ligne contient le même nombre de cellules.
    cellules.resize(lignes);
    for (int ligne = 0; ligne < lignes; ++ligne) {
        cellules[ligne].resize(colonnes);
    }
}

Grille::~Grille() {
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    return cellules.at(ligne).at(colonne);
}

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules.at(ligne).at(colonne);
}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

bool Grille::estEgale(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            if (cellules[ligne][colonne].estVivante()
                != autre.cellules[ligne][colonne].estVivante()) {
                return false;
            }
        }
    }

    return true;
}
