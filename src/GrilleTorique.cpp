#include "GrilleTorique.h"

// Si une coordonnée sort de la grille, elle revient par le bord opposé.
static int traverserBord(int position, int taille)
{
    // Par exemple, au-dessus de la ligne zéro se trouve la dernière ligne.
    if (position < 0) {
        return taille - 1;
    }
    if (position == taille) {
        return 0;
    }
    return position;
}

GrilleTorique::GrilleTorique(int lignes, int colonnes)
    : Grille(lignes, colonnes)
{
}

int GrilleTorique::compterVoisinesVivantes(int ligne, int colonne) const
{
    int compte = 0;
    int lignes = getLignes();
    int colonnes = getColonnes();

    int premierDecalageLigne = -1;
    int dernierDecalageLigne = 1;
    int premierDecalageColonne = -1;
    int dernierDecalageColonne = 1;

    // Sur une grille de deux lignes, le haut et le bas mènent à la même ligne.
    if (lignes <= 2) {
        dernierDecalageLigne = 0;
    }
    if (lignes == 1) {
        premierDecalageLigne = 0;
    }

    // Le même principe s'applique aux colonnes.
    if (colonnes <= 2) {
        dernierDecalageColonne = 0;
    }
    if (colonnes == 1) {
        premierDecalageColonne = 0;
    }

    for (int dl = premierDecalageLigne; dl <= dernierDecalageLigne; ++dl) {
        for (int dc = premierDecalageColonne; dc <= dernierDecalageColonne; ++dc) {
            // La cellule du milieu ne compte jamais dans ses propres voisines.
            if (dl == 0 && dc == 0) {
                continue;
            }

            // On ramène les deux coordonnées dans la grille avant de lire la cellule.
            int ligneVoisine = traverserBord(ligne + dl, lignes);
            int colonneVoisine = traverserBord(colonne + dc, colonnes);
            if (getCellule(ligneVoisine, colonneVoisine).estVivante()) {
                ++compte;
            }
        }
    }

    return compte;
}
