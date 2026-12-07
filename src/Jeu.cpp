#include "Jeu.h"
#include "Affichage.h"

#include <vector>

Jeu::Jeu(Grille& grille, Regle& regle)
    : grille(grille), regle(regle), iteration(0) {
}

Grille& Jeu::getGrille() {
    return grille;
}

bool Jeu::iterationSuivante() {
    int lignes = grille.getLignes();
    int colonnes = grille.getColonnes();
    std::vector<std::vector<Cellule>> prochaineGrille(lignes, std::vector<Cellule>(colonnes));

    // On calcule les états dans un tableau à part.
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            Cellule& cellule = grille.getCellule(ligne, colonne);
            int voisines = grille.compterVoisinesVivantes(ligne, colonne);
            EtatCellule& prochainEtat = regle.prochainEtat(cellule.getEtat(), voisines);
            prochaineGrille[ligne][colonne].setEtat(prochainEtat);
        }
    }

    // Une fois tous les états connus, on les recopie dans la grille.
    bool changement = false;
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            Cellule& actuelle = grille.getCellule(ligne, colonne);
            Cellule& prochaine = prochaineGrille[ligne][colonne];

            if (actuelle.estVivante() != prochaine.estVivante()) {
                changement = true;
            }
            actuelle = prochaine;
        }
    }

    return changement;
}

void Jeu::lancer(Affichage& affichage, int iterationsMax) {
    if (!affichage.estOuvert()) {
        return;
    }

    affichage.afficher(grille, iteration);

    while (iteration < iterationsMax && affichage.estOuvert()) {
        bool changement = iterationSuivante();
        ++iteration;
        affichage.afficher(grille, iteration);

        if (!changement) {
            break;
        }
    }
}
