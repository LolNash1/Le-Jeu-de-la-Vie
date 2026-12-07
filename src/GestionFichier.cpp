#include "GestionFichier.h"
#include "ErreurFichier.h"
#include "EtatVivant.h"
#include "GrilleBornee.h"
#include "GrilleTorique.h"

#include <fstream>
#include <sstream>

std::unique_ptr<Grille> GestionFichier::lire(std::string chemin, bool torique) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir " + chemin);
    }

    // La première ligne contient le nombre de lignes puis de colonnes.
    std::string premiereLigne;
    std::getline(fichier, premiereLigne);
    std::istringstream dimensions(premiereLigne);

    int lignes = 0;
    int colonnes = 0;
    std::string valeurEnTrop;
    dimensions >> lignes >> colonnes;
    if (!dimensions || lignes <= 0 || colonnes <= 0 || (dimensions >> valeurEnTrop)) {
        throw ErreurFichier("La premiere ligne doit donner deux dimensions positives.");
    }

    std::unique_ptr<Grille> grille;
    if (torique) {
        grille = std::make_unique<GrilleTorique>(lignes, colonnes);
    } else {
        grille = std::make_unique<GrilleBornee>(lignes, colonnes);
    }

    // Les cellules sont mortes au départ. Seuls les 1 changent leur état.
    for (int ligne = 0; ligne < lignes; ++ligne) {
        std::string texte;
        std::getline(fichier, texte);
        std::istringstream ligneFichier(texte);
        std::string numeroLigne = std::to_string(ligne + 2);

        for (int colonne = 0; colonne < colonnes; ++colonne) {
            std::string valeur;
            ligneFichier >> valeur;

            if (valeur == "1") {
                grille->getCellule(ligne, colonne).setEtat(EtatVivant::instance());
            } else if (valeur != "0") {
                throw ErreurFichier("Il faut un 0 ou un 1 a la ligne " + numeroLigne);
            }
        }

        if (ligneFichier >> valeurEnTrop) {
            throw ErreurFichier("Trop de cellules a la ligne " + numeroLigne);
        }
    }

    if (fichier >> valeurEnTrop) {
        throw ErreurFichier("Trop de lignes dans " + chemin);
    }

    return grille;
}

void GestionFichier::ecrire(Grille& grille, std::string chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible de creer " + chemin);
    }

    int lignes = grille.getLignes();
    int colonnes = grille.getColonnes();
    fichier << lignes << ' ' << colonnes << '\n';

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            if (colonne > 0) {
                fichier << ' ';
            }
            fichier << grille.getCellule(ligne, colonne).estVivante();
        }
        fichier << '\n';
    }

    fichier.close();
    if (!fichier) {
        throw ErreurFichier("Erreur pendant l'ecriture de " + chemin);
    }
}
