#include "GestionFichier.h"
#include "ErreurFichier.h"
#include "EtatVivant.h"
#include "GrilleBornee.h"
#include "GrilleTorique.h"

#include <fstream>
#include <sstream>

static void remplirGrille(std::ifstream& fichier, Grille& grille, std::string chemin)
{
    // Les cellules sont mortes au départ. Seuls les 1 changent leur état.
    std::string valeurEnTrop;

    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        std::string texte;
        std::getline(fichier, texte);
        // On vérifie chaque ligne séparément pour garder le format de la grille.
        std::istringstream ligneFichier(texte);
        // La première ligne contient les dimensions. Les cellules commencent à la ligne 2.
        std::string numeroLigne = std::to_string(ligne + 2);

        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            std::string valeur;
            ligneFichier >> valeur;
            if (valeur == "1") {
                grille.getCellule(ligne, colonne).setEtat(EtatVivant::instance());
            } else if (valeur != "0") {
                throw ErreurFichier("Il faut un 0 ou un 1 a la ligne "
                    + numeroLigne);
            }
        }

        // Après la dernière colonne, la ligne ne doit plus contenir de valeurs.
        if (ligneFichier >> valeurEnTrop) {
            throw ErreurFichier("Trop de cellules a la ligne " + numeroLigne);
        }
    }

    if (fichier >> valeurEnTrop) {
        throw ErreurFichier("Trop de lignes dans " + chemin);
    }
}

Grille* GestionFichier::lire(std::string chemin, bool torique)
{
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir " + chemin);
    }

    // La première ligne contient le nombre de lignes puis de colonnes.
    std::string premiereLigne;
    std::getline(fichier, premiereLigne);

    // istringstream permet de lire les deux nombres dans cette seule ligne.
    std::istringstream dimensions(premiereLigne);

    int lignes = 0;
    int colonnes = 0;
    std::string valeurEnTrop;
    dimensions >> lignes >> colonnes;

    if (!dimensions || lignes <= 0 || colonnes <= 0) {
        throw ErreurFichier("La premiere ligne doit donner deux dimensions positives.");
    }

    if (dimensions >> valeurEnTrop) {
        throw ErreurFichier("La premiere ligne doit contenir seulement les dimensions.");
    }

    // On crée la grille une fois les dimensions vérifiées.
    Grille* grille = nullptr;
    if (torique) {
        grille = new GrilleTorique(lignes, colonnes);
    } else {
        grille = new GrilleBornee(lignes, colonnes);
    }

    try {
        remplirGrille(fichier, *grille, chemin);
    } catch (...) {
        // Si la lecture échoue, main ne recevra jamais ce pointeur.
        delete grille;
        throw;
    }

    return grille;
}

void GestionFichier::ecrire(Grille& grille, std::string chemin)
{
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible de creer " + chemin);
    }

    int lignes = grille.getLignes();
    int colonnes = grille.getColonnes();

    // On reprend le même format qu'en entrée pour pouvoir relire ce fichier.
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

    // On ferme le fichier avant de vérifier que toute l'écriture a réussi.
    fichier.close();
    if (!fichier) {
        throw ErreurFichier("Erreur pendant l'ecriture de " + chemin);
    }
}
