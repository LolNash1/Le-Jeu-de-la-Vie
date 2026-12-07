#include "EtatCellule.h"   // la déclaration de la classe (guillemets = fichier du projet)
#include <iostream>        // pour std::cout

// "EtatCellule::" indique à quelle classe appartient la fonction définie.
EtatCellule::EtatCellule() {
    // Message affiché à chaque construction (on le voit dans la sortie du programme).
    std::cout << "Construction de EtatCellule" << std::endl;   // endl = retour à la ligne
}

EtatCellule::~EtatCellule() {
    std::cout << "Destruction de EtatCellule" << std::endl;
}
