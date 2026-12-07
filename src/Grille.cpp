#include "Grille.h"

#include <cstddef>
#include <stdexcept>

Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes) {
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives.");
    }
    cellules.resize(static_cast<std::size_t>(lignes) * colonnes);
}

Grille::~Grille() {
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    if (ligne < 0 || ligne >= lignes || colonne < 0 || colonne >= colonnes) {
        throw std::out_of_range("Cellule hors de la grille.");
    }

    // Le tableau range les cellules ligne par ligne.
    return cellules[static_cast<std::size_t>(ligne) * colonnes + colonne];
}

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    if (ligne < 0 || ligne >= lignes || colonne < 0 || colonne >= colonnes) {
        throw std::out_of_range("Cellule hors de la grille.");
    }
    return cellules[static_cast<std::size_t>(ligne) * colonnes + colonne];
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

    for (std::size_t i = 0; i < cellules.size(); ++i) {
        if (cellules[i].estVivante() != autre.cellules[i].estVivante()) {
            return false;
        }
    }

    return true;
}
