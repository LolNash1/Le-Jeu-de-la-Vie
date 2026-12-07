#include "Affichage.h"
#include "EtatVivant.h"
#include "GrilleBornee.h"
#include "GrilleTorique.h"
#include "Jeu.h"
#include "RegleConway.h"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

// Les tests utilisent le vrai Jeu avec un affichage qui retient seulement le numéro du tour.
class AffichageTest : public Affichage
{
public:
    int derniereIteration = 0;

    void afficher(Grille&, int iteration) override
    {
        derniereIteration = iteration;
    }

    bool estOuvert() override
    {
        return true;
    }
};

void verifierEvolution(std::string nom, Grille& depart, const Grille& attendue,
                       int iterationsMax, int toursAttendus)
{
    RegleConway regle;
    Jeu jeu(depart, regle);
    AffichageTest affichage;
    jeu.lancer(affichage, iterationsMax);

    // Le résultat attendu est préparé avant de lancer le jeu.
    if (!jeu.getGrille().estEgale(attendue)) {
        throw std::runtime_error(nom + " : la grille obtenue est differente.");
    }
    if (affichage.derniereIteration != toursAttendus) {
        throw std::runtime_error(nom + " : arret au mauvais tour.");
    }
    std::cout << nom << " : OK\n";
}

int main()
{
    try {
        EtatVivant& vivant = EtatVivant::instance();
        GrilleBornee horizontale(5, 5);
        GrilleBornee verticale(5, 5);

        // Le clignotant part à l'horizontale et pivote au premier tour.
        for (int position = 1; position <= 3; ++position) {
            horizontale.getCellule(2, position).setEtat(vivant);
            verticale.getCellule(position, 2).setEtat(vivant);
        }

        // Le jeu modifie la grille de départ. Chaque test part de sa propre copie.
        GrilleBornee clignotant = horizontale;
        verifierEvolution("Clignotant apres 1 tour", clignotant, verticale, 1, 1);

        // Après un nombre pair de tours, le motif revient à l'horizontale.
        clignotant = horizontale;
        verifierEvolution("Clignotant apres 12 tours", clignotant, horizontale, 12, 12);

        // Un carré de quatre cellules doit rester identique et faire arrêter le jeu.
        GrilleBornee bloc(4, 4);
        for (int ligne = 1; ligne <= 2; ++ligne) {
            for (int colonne = 1; colonne <= 2; ++colonne) {
                bloc.getCellule(ligne, colonne).setEtat(vivant);
            }
        }

        GrilleBornee blocAttendu = bloc;
        verifierEvolution("Arret sur une grille stable", bloc, blocAttendu, 50, 1);

        // Avec les bords reliés, trois coins vivants suffisent à allumer le quatrième.
        GrilleTorique torique(5, 5);
        torique.getCellule(0, 0).setEtat(vivant);
        torique.getCellule(0, 4).setEtat(vivant);
        torique.getCellule(4, 0).setEtat(vivant);

        GrilleTorique coinsAttendus = torique;
        coinsAttendus.getCellule(4, 4).setEtat(vivant);
        verifierEvolution("Naissance au bord torique", torique, coinsAttendus, 1, 1);
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
