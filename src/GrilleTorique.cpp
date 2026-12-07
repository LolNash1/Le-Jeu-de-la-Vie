#include "GrilleTorique.h"

GrilleTorique::GrilleTorique(int lignes, int colonnes)
    : Grille(lignes, colonnes) {
}

int GrilleTorique::compterVoisinesVivantes(int ligne, int colonne) const {
    int compte = 0;
    int lignes = getLignes();
    int colonnes = getColonnes();

    // Sur une petite grille, plusieurs décalages peuvent viser la même case.
    int premierDl = lignes == 1 ? 0 : -1;
    int dernierDl = lignes > 2 ? 1 : 0;
    int premierDc = colonnes == 1 ? 0 : -1;
    int dernierDc = colonnes > 2 ? 1 : 0;

    for (int dl = premierDl; dl <= dernierDl; ++dl) {
        for (int dc = premierDc; dc <= dernierDc; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;
            }

            // En sortant d'un côté, on revient par le bord opposé.
            int l = (ligne + dl + lignes) % lignes;
            int c = (colonne + dc + colonnes) % colonnes;
            if (getCellule(l, c).estVivante()) {
                ++compte;
            }
        }
    }

    return compte;
}
