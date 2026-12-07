#include "AffichageConsole.h"
#include "AffichageSFML.h"
#include "GestionFichier.h"
#include "Jeu.h"
#include "RegleConway.h"

#include <exception>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 5) {
        std::cerr << "Usage : ./main fichier.txt console|graphique "
                     "[iterations] [--torique]\n";
        return 1;
    }

    std::string fichier = argv[1];
    std::string mode = argv[2];
    if (mode != "console" && mode != "graphique") {
        std::cerr << "Choisis console ou graphique.\n";
        return 1;
    }

    int iterations = 50;
    int argument = 3;
    if (argument < argc && std::string(argv[argument]) != "--torique") {
        std::istringstream nombre(argv[argument]);
        std::string surplus;
        if (!(nombre >> iterations) || iterations <= 0 || (nombre >> surplus)) {
            std::cerr << "Entre un nombre entier positif d'iterations.\n";
            return 1;
        }
        ++argument;
    }

    bool torique = false;
    if (argument < argc && std::string(argv[argument]) == "--torique") {
        torique = true;
        ++argument;
    }
    if (argument != argc) {
        std::cerr << "Argument inconnu.\n";
        return 1;
    }

    try {
        Jeu jeu(GestionFichier::lire(fichier, torique),
                std::make_unique<RegleConway>());

        if (mode == "console") {
            AffichageConsole affichage(fichier);
            jeu.lancer(affichage, iterations);
        } else {
            Grille& grille = jeu.getGrille();
            AffichageSFML affichage(grille.getLignes(), grille.getColonnes());
            jeu.lancer(affichage, iterations);
        }
    } catch (std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
