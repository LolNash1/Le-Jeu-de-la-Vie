#include "Grille.h"

#include <stdexcept>

// La grille connaît sa taille et crée elle-même les cellules.
Grille::Grille(int lignes, int colonnes)
    : lignes(lignes), colonnes(colonnes)
{
    if (lignes <= 0 || colonnes <= 0) {
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives.");
    }

    // Chaque ligne contient le même nombre de cellules.
    cellules.resize(lignes);
    for (int ligne = 0; ligne < lignes; ++ligne) {
        cellules[ligne].resize(colonnes);
    }
}

Grille::~Grille()
{}

// at vérifie les indices. La référence permet de modifier la cellule de la grille.
Cellule& Grille::getCellule(int ligne, int colonne)
{
    return cellules.at(ligne).at(colonne);
}

// Cette version sert quand on veut seulement lire la grille.
const Cellule& Grille::getCellule(int ligne, int colonne) const
{
    return cellules.at(ligne).at(colonne);
}

int Grille::getLignes() const
{
    return lignes;
}
int Grille::getColonnes() const
{
    return colonnes;
}

// Les tests utilisent cette méthode pour comparer le résultat à la grille attendue.
bool Grille::estEgale(const Grille& autre) const
{
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            if (cellules[ligne][colonne].estVivante() !=
                autre.cellules[ligne][colonne].estVivante()) {
                return false;
            }
        }
    }

    return true;
}
