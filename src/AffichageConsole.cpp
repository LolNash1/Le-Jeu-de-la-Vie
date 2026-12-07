#include "AffichageConsole.h"
#include "GestionFichier.h"

#include <filesystem>

AffichageConsole::AffichageConsole(std::string fichierEntree) {
    std::filesystem::path chemin(fichierEntree);
    dossierSortie = chemin.stem().string() + "_out";
    std::filesystem::create_directories(dossierSortie);
}

void AffichageConsole::afficher(Grille& grille, int iteration) {
    std::string nomFichier = "iteration_" + std::to_string(iteration) + ".txt";
    GestionFichier::ecrire(grille, dossierSortie + "/" + nomFichier);
}

bool AffichageConsole::estOuvert() {
    // En console, c'est Jeu qui décide quand la simulation s'arrête.
    return true;
}