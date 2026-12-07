#include "AffichageConsole.h"
#include "GestionFichier.h"

#include <filesystem>

AffichageConsole::AffichageConsole(std::string fichierEntree) {
    std::filesystem::path chemin(fichierEntree);
    dossierSortie = chemin.stem().string() + "_out";
    if (std::filesystem::is_directory(dossierSortie)) {
        // On garde les anciens exports pour que la nouvelle série parte de zéro.
        int numero = 1;
        std::string archive = dossierSortie + ".1";
        while (std::filesystem::exists(archive)) {
            ++numero;
            archive = dossierSortie + "." + std::to_string(numero);
        }
        std::filesystem::rename(dossierSortie, archive);
    }

    std::filesystem::create_directory(dossierSortie);
}

void AffichageConsole::afficher(Grille& grille, int iteration) {
    if (iteration == 0) {
        return;
    }

    std::string nomFichier = "iteration_" + std::to_string(iteration) + ".txt";
    GestionFichier::ecrire(grille, dossierSortie + "/" + nomFichier);
}

bool AffichageConsole::estOuvert() {
    // En console, c'est Jeu qui décide quand la simulation s'arrête.
    return true;
}