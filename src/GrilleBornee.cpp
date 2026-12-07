#include "GrilleBornee.h"

// La classe mère construit le tableau. Ici, on choisit comment compter les voisines.
GrilleBornee::GrilleBornee(int lignes, int colonnes)
    : Grille(lignes, colonnes)
{
}

int GrilleBornee::compterVoisinesVivantes(int ligne, int colonne) const
{
    int compte = 0;
    int lignes = getLignes();
    int colonnes = getColonnes();

    // Les décalages -1, 0 et 1 parcourent les cases autour de la cellule.
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            // Le décalage (0, 0) correspond à la cellule elle-même.
            if (dl == 0 && dc == 0) {
                continue;
            }

            int l = ligne + dl;
            int c = colonne + dc;
            // En mode borné, on passe les positions qui sortent de la grille.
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
