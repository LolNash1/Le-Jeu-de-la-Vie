#include "GrilleBornee.h"
#include <iostream>

// Après les deux-points : liste d'initialisation. On appelle ici le constructeur de la
// classe mère Grille(lignes, colonnes), qui crée réellement le tableau de cellules.
// Il est exécuté avant le corps de ce constructeur (d'où l'ordre des messages).
GrilleBornee::GrilleBornee(int lignes, int colonnes) : Grille(lignes, colonnes) {
    std::cout << "Construction de GrilleBornee" << std::endl;
}

GrilleBornee::~GrilleBornee() {
    std::cout << "Destruction de GrilleBornee" << std::endl;
    // Ensuite, le destructeur de Grille s'exécute automatiquement.
}

// Compte les voisines vivantes de la cellule (l, c) parmi les 8 cases qui l'entourent :
//
//      (l-1,c-1) (l-1,c) (l-1,c+1)
//      (l  ,c-1) (l  ,c) (l  ,c+1)     <- (l, c) est la cellule au centre
//      (l+1,c-1) (l+1,c) (l+1,c+1)
//
int GrilleBornee::compterVoisinesVivantes(int l, int c) const {
    int compte = 0;   // nombre de voisines vivantes trouvées

    // dl = décalage en lignes (-1, 0, +1) ; dc = décalage en colonnes (-1, 0, +1).
    // Les deux boucles imbriquées parcourent donc les 9 cases autour de (l, c).
    for (int dl = -1; dl <= 1; dl++) {
        for (int dc = -1; dc <= 1; dc++) {
            // (0, 0) = la cellule elle-même : on la saute avec "continue"
            // (continue = passer directement au tour de boucle suivant).
            if (dl == 0 && dc == 0)
                continue;  // la cellule elle-même n'est pas sa voisine

            // Coordonnées de la voisine examinée.
            int vl = l + dl;
            int vc = c + dc;

            // Si la voisine sort de la grille, on l'ignore (hors du bord = rien).
            if (vl < 0 || vl >= getLignes() || vc < 0 || vc >= getColonnes())
                continue;  // en dehors de la grille : on ignore

            // Sinon on regarde si elle est vivante et on la compte.
            if (getCellule(vl, vc).estVivante())
                compte++;
        }
    }
    return compte;
}
