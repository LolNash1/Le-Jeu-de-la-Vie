#ifndef JEU_H
#define JEU_H

#include "Grille.h"
#include "Regle.h"

class Affichage;

class Jeu {
private:
    Grille& grille;
    Regle& regle;
    int iteration;

    bool iterationSuivante();

public:
    Jeu(Grille& grille, Regle& regle);

    void lancer(Affichage& affichage, int iterationsMax);
    Grille& getGrille();
};

#endif
