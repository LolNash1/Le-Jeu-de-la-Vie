#include "Jeu.h"
#include "Affichage.h"

#include <cstddef>
#include <utility>
#include <vector>

Jeu::Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)), iteration(0) {
}

Grille& Jeu::getGrille() {
    return *grille;
}

bool Jeu::iterationSuivante() {
    int lignes = grille->getLignes();
    int colonnes = grille->getColonnes();
    std::vector<EtatCellule*> prochainsEtats;

    // Toute la génération est calculée à partir de la grille du tour précédent.
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            Cellule& cellule = grille->getCellule(l, c);
            int voisins = grille->compterVoisinesVivantes(l, c);
            EtatCellule& etat = regle->prochainEtat(cellule.getEtat(), voisins);
            prochainsEtats.push_back(&etat);
        }
    }

    bool changement = false;
    std::size_t indice = 0;

    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            Cellule& cellule = grille->getCellule(l, c);
            EtatCellule& etat = *prochainsEtats[indice];

            if (cellule.estVivante() != etat.estVivante()) {
                changement = true;
            }

            cellule.setEtat(etat);
            ++indice;
        }
    }

    return changement;
}

void Jeu::lancer(Affichage& affichage, int iterationsMax) {
    if (!affichage.estOuvert()) {
        return;
    }

    affichage.afficher(*grille, iteration);

    while (iteration < iterationsMax && affichage.estOuvert()) {
        bool changement = iterationSuivante();
        ++iteration;
        affichage.afficher(*grille, iteration);

        if (!changement) {
            break;
        }
    }
}