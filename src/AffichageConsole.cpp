#include "AffichageConsole.h"
#include "GestionFichier.h"

#include <filesystem>

AffichageConsole::AffichageConsole(std::string fichierEntree)
{
    // stem récupère le nom sans l'extension : planeur.txt donne planeur.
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

        // Par exemple, planeur_out devient planeur_out.1 si ce nom est libre.
        std::filesystem::rename(dossierSortie, archive);
    }

    std::filesystem::create_directory(dossierSortie);
}

void AffichageConsole::afficher(Grille& grille, int iteration)
{
    // Le tour zéro est la grille d'entrée. On exporte à partir du premier calcul.
    if (iteration == 0) {
        return;
    }

    std::string nomFichier = "iteration_" + std::to_string(iteration) + ".txt";
    // L'affichage choisit le nom. GestionFichier se charge du contenu.
    GestionFichier::ecrire(grille, dossierSortie + "/" + nomFichier);
}

bool AffichageConsole::estOuvert()
{
    // En console, c'est Jeu qui décide quand la simulation s'arrête.
    return true;
}
