#include "Grille.h"
#include <iostream>
#include <stdexcept>      // classes d'exceptions standard : invalid_argument, out_of_range

Grille::Grille(int lignes, int colonnes) {
    // Vérification d'abord : une grille de taille nulle ou négative n'a aucun sens.
    // "throw" lance une EXCEPTION : l'exécution du constructeur s'arrête et l'erreur
    // remonte jusqu'au "catch" le plus proche (dans main.cpp).
    if (lignes <= 0 || colonnes <= 0)
        throw std::invalid_argument("Les dimensions de la grille doivent etre positives");

    // "this->lignes" = l'attribut de la classe ; "lignes" seul = le paramètre.
    this->lignes = lignes;
    this->colonnes = colonnes;

    // resize crée directement lignes*colonnes cellules. Chaque Cellule est construite
    // par son constructeur par défaut : donc toutes sont mortes au départ.
    cellules.resize(lignes * colonnes);

    std::cout << "Construction de Grille (" << lignes << "x" << colonnes << ")" << std::endl;
}

Grille::~Grille() {
    std::cout << "Destruction de Grille" << std::endl;
    // Le vector libère tout seul ses cellules : rien à faire à la main.
}

Cellule& Grille::getCellule(int l, int c) {
    // Protection : sans cette vérification, un indice faux écrirait n'importe où en mémoire.
    if (l < 0 || l >= lignes || c < 0 || c >= colonnes)
        throw std::out_of_range("Cellule hors de la grille");

    // Conversion (ligne, colonne) -> indice dans le tableau à une dimension.
    return cellules[l * colonnes + c];
}

// Même chose pour une grille "const" (en lecture seule).
const Cellule& Grille::getCellule(int l, int c) const {
    if (l < 0 || l >= lignes || c < 0 || c >= colonnes)
        throw std::out_of_range("Cellule hors de la grille");
    return cellules[l * colonnes + c];
}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

bool Grille::estEgale(const Grille& autre) const {
    // Deux grilles de tailles différentes ne peuvent pas être égales.
    // (On a le droit de lire "autre.lignes" : on est dans la même classe.)
    if (lignes != autre.lignes || colonnes != autre.colonnes)
        return false;

    // On compare cellule par cellule ; dès qu'une différence apparaît, on s'arrête.
    for (int l = 0; l < lignes; l++) {
        for (int c = 0; c < colonnes; c++) {
            if (getCellule(l, c).estVivante() != autre.getCellule(l, c).estVivante())
                return false;
        }
    }
    return true;   // aucune différence trouvée
}
