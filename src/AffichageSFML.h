#ifndef AFFICHAGESFML_H
#define AFFICHAGESFML_H

#include <SFML/Graphics.hpp>
#include "Affichage.h"

class AffichageSFML : public Affichage
{
private:
    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;

    void dessinerGrille(Grille& grille);
    void attendreProchainTour();

public:
    AffichageSFML(int lignes, int colonnes);
    void choisirCellules(Grille& grille);
    bool estOuvert() override;
    void afficher(Grille& grille, int iteration) override;
};

#endif
