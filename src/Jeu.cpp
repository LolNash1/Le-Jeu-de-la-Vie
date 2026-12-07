#include "Jeu.h"
#include "Affichage.h"

#include <vector>

// Le jeu utilise la grille et la règle déjà créées dans main.
Jeu::Jeu(Grille& grille, Regle& regle)
    : grille(grille),
      regle(regle),
      iteration(0)
{
}

Grille& Jeu::getGrille()
{
    return grille;
}

bool Jeu::iterationSuivante()
{
    int lignes = grille.getLignes();
    int colonnes = grille.getColonnes();

    // Le tableau temporaire a les mêmes dimensions que la grille du jeu.
    std::vector<std::vector<Cellule>> prochaineGrille(
        lignes, std::vector<Cellule>(colonnes));

    // On lit toujours les voisines dans la grille du tour actuel.
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            Cellule& cellule = grille.getCellule(ligne, colonne);
            // La grille compte les voisines. La règle décide du nouvel état.
            int voisines = grille.compterVoisinesVivantes(ligne, colonne);
            EtatCellule& prochainEtat =
                regle.prochainEtat(cellule.getEtat(), voisines);
            // On range le résultat à la même position dans le tableau temporaire.
            prochaineGrille[ligne][colonne].setEtat(prochainEtat);
        }
    }

    // Quand tous les calculs sont prêts, on met à jour la grille.
    bool changement = false;

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            Cellule& actuelle = grille.getCellule(ligne, colonne);
            Cellule& prochaine = prochaineGrille[ligne][colonne];

            // Une seule différence suffit pour savoir que la grille évolue encore.
            if (actuelle.estVivante() != prochaine.estVivante()) {
                changement = true;
            }
            actuelle.setEtat(prochaine.getEtat());
        }
    }

    return changement;
}

void Jeu::lancer(Affichage& affichage, int iterationsMax)
{
    if (!affichage.estOuvert()) {
        return;
    }

    // Au lancement, on montre la grille de départ au tour zéro.
    affichage.afficher(grille, iteration);

    // La limite et la fermeture de la fenêtre peuvent arrêter la boucle.
    while (iteration < iterationsMax && affichage.estOuvert()) {
        bool changement = iterationSuivante();

        // Le numéro avance après le calcul, avant d'afficher le résultat.
        ++iteration;
        affichage.afficher(grille, iteration);

        // Si aucune cellule n'a changé, la grille est stable.
        if (!changement) {
            break;
        }
    }
}
