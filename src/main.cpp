#include "AffichageConsole.h"
#include "AffichageSFML.h"
#include "EtatVivant.h"
#include "GestionFichier.h"
#include "GrilleBornee.h"
#include "Jeu.h"
#include "RegleConway.h"

#include <exception>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

static int entierPositif(std::string texte) {
    std::istringstream saisie(texte);
    int nombre = 0;
    char surplus;

    if (!(saisie >> nombre) || nombre <= 0 || (saisie >> surplus)) {
        throw std::invalid_argument("Entre un entier positif.");
    }
    return nombre;
}

static std::string demander(std::string question) {
    std::cout << question;
    std::string reponse;
    std::getline(std::cin, reponse);
    return reponse;
}

static std::unique_ptr<Grille> creerGrille(int hauteur, int largeur) {
    auto grille = std::make_unique<GrilleBornee>(hauteur, largeur);
    EtatVivant& vivant = EtatVivant::instance();

    // On place un planeur au milieu si la grille est assez grande.
    if (hauteur >= 3 && largeur >= 3) {
        int ligne = (hauteur - 3) / 2;
        int colonne = (largeur - 3) / 2;
        grille->getCellule(ligne, colonne + 1).setEtat(vivant);
        grille->getCellule(ligne + 1, colonne + 2).setEtat(vivant);
        grille->getCellule(ligne + 2, colonne).setEtat(vivant);
        grille->getCellule(ligne + 2, colonne + 1).setEtat(vivant);
        grille->getCellule(ligne + 2, colonne + 2).setEtat(vivant);
    } else {
        grille->getCellule(hauteur / 2, largeur / 2).setEtat(vivant);
    }

    return grille;
}

int main(int argc, char* argv[]) {
    if (argc != 1 && (argc < 3 || argc > 5)) {
        std::cerr << "Usage : ./main fichier.txt console|graphique "
                     "[iterations] [--torique]\n";
        return 1;
    }

    try {
        std::string fichier;
        std::string mode = "graphique";
        int iterations = 50;
        std::unique_ptr<Grille> grille;

        if (argc == 1) {
            int largeur = entierPositif(demander("Largeur (nombre de colonnes) : "));
            int hauteur = entierPositif(demander("Hauteur (nombre de lignes) : "));
            std::string reponse = demander("Nombre maximum d'iterations [50] : ");
            if (!reponse.empty()) {
                iterations = entierPositif(reponse);
            }
            grille = creerGrille(hauteur, largeur);
        } else {
            fichier = argv[1];
            mode = argv[2];
            if (mode != "console" && mode != "graphique") {
                throw std::invalid_argument("Choisis console ou graphique.");
            }

            // L'option torique, si présente, est toujours le dernier argument.
            int dernier = argc - 1;
            bool torique = dernier >= 3 && std::string(argv[dernier]) == "--torique";
            if (torique) {
                --dernier;
            }

            if (dernier == 3) {
                iterations = entierPositif(argv[3]);
            } else if (dernier > 3) {
                throw std::invalid_argument("Argument inconnu.");
            }

            grille = GestionFichier::lire(fichier, torique);
        }

        RegleConway regle;
        Jeu jeu(*grille, regle);

        if (mode == "console") {
            AffichageConsole affichage(fichier);
            jeu.lancer(affichage, iterations);
        } else {
            AffichageSFML affichage(grille->getLignes(), grille->getColonnes());
            jeu.lancer(affichage, iterations);
        }
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
