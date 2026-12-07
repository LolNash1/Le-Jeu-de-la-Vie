#include "GrilleTorique.h"
#include <iostream>

// Appel du constructeur de la classe mère dans la liste d'initialisation (voir GrilleBornee.cpp).
GrilleTorique::GrilleTorique(int lignes, int colonnes) : Grille(lignes, colonnes) {
    std::cout << "Construction de GrilleTorique" << std::endl;
}

GrilleTorique::~GrilleTorique() {
    std::cout << "Destruction de GrilleTorique" << std::endl;
}

int GrilleTorique::compterVoisinesVivantes(int l, int c) const {
    int compte = 0;

    // Même parcours des 8 cases voisines que pour la grille bornée...
    for (int dl = -1; dl <= 1; dl++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dl == 0 && dc == 0)
                continue;   // on saute la cellule elle-même

            // ... mais ici, au lieu d'ignorer ce qui sort de la grille, on "fait le tour"
            // grâce au MODULO (%) : le reste de la division.
            //
            // Exemple avec 5 lignes : la ligne -1 (au-dessus de la ligne 0) doit devenir la ligne 4.
            //   (0 + -1 + 5) % 5 = 4 % 5 = 4   OK
            // Et la ligne 5 (sous la ligne 4) doit devenir la ligne 0.
            //   (4 + 1 + 5) % 5 = 10 % 5 = 0   OK
            //
            // Pourquoi "+ getLignes()" ? En C++, -1 % 5 donne -1 (et non 4) : on ajoute
            // donc la taille avant le modulo pour que le nombre ne soit jamais négatif.
            //
            int vl = (l + dl + getLignes()) % getLignes();
            int vc = (c + dc + getColonnes()) % getColonnes();

            // Cas très particulier : sur une grille minuscule (par exemple 1 colonne),
            // faire le tour complet peut ramener sur la cellule de départ.
            // Une cellule n'est jamais sa propre voisine : on l'ignore.
            if (vl == l && vc == c)
                continue;  // très petite grille : on ne se compte pas soi-même

            if (getCellule(vl, vc).estVivante())
                compte++;
        }
    }
    return compte;
}
