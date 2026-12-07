#pragma once

#include <memory>
#include "Grille.h"
#include "Regle.h"

class Affichage;

class Jeu {
private:
    std::unique_ptr<Grille> grille;
    std::unique_ptr<Regle> regle;
    int iteration;

    bool iterationSuivante();

public:
    Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle);

    void lancer(Affichage& affichage, int iterationsMax);
    Grille& getGrille();
};