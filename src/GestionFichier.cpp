#include "GestionFichier.h"
#include "ErreurFichier.h"
#include "EtatVivant.h"
#include "GrilleBornee.h"
#include "GrilleTorique.h"

#include <fstream>

std::unique_ptr<Grille> GestionFichier::lire(std::string chemin, bool torique) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir " + chemin);
    }

    int lignes = 0;
    int colonnes = 0;
    if (!(fichier >> lignes >> colonnes) || lignes <= 0 || colonnes <= 0) {
        throw ErreurFichier("Dimensions invalides.");
    }

    std::unique_ptr<Grille> grille;
    if (torique) {
        grille = std::make_unique<GrilleTorique>(lignes, colonnes);
    } else {
        grille = std::make_unique<GrilleBornee>(lignes, colonnes);
    }

    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            std::string valeur;
            if (!(fichier >> valeur) || (valeur != "0" && valeur != "1")) {
                throw ErreurFichier("Il faut un 0 ou un 1 pour chaque cellule.");
            }

            // Les cellules sont déjà mortes à la création de la grille.
            if (valeur == "1") {
                grille->getCellule(l, c).setEtat(EtatVivant::instance());
            }
        }
    }

    std::string surplus;
    if (fichier >> surplus) {
        throw ErreurFichier("Trop de valeurs dans " + chemin);
    }

    return grille;
}

void GestionFichier::ecrire(Grille& grille, std::string chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible de creer " + chemin);
    }

    fichier << grille.getLignes() << ' ' << grille.getColonnes() << '\n';

    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (c > 0) {
                fichier << ' ';
            }
            fichier << grille.getCellule(l, c).estVivante();
        }
        fichier << '\n';
    }

    fichier.close();
    if (!fichier) {
        throw ErreurFichier("Erreur pendant l'ecriture de " + chemin);
    }
}