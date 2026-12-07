#include "GrilleBornee.h"

GrilleBornee::GrilleBornee(int lignes, int colonnes)
    : Grille(lignes, colonnes) {
}

int GrilleBornee::compterVoisinesVivantes(int ligne, int colonne) const {
    int compte = 0;
    int lignes = getLignes();
    int colonnes = getColonnes();

    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dl == 0 && dc == 0) {
                continue;
            }

            int l = ligne + dl;
            int c = colonne + dc;
            if (l < 0 || l >= lignes || c < 0 || c >= colonnes) {
                continue;
            }
            if (getCellule(l, c).estVivante()) {
                ++compte;
            }
        }
    }

    return compte;
}
