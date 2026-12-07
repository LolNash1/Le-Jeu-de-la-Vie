#pragma once

#include <SFML/Graphics.hpp>
#include "Affichage.h"

class AffichageSFML : public Affichage {
private:
    sf::RenderWindow fenetre;
    int tailleCellule;
    int delaiMs;

public:
    AffichageSFML(int lignes, int colonnes);
    bool estOuvert() override;
    void afficher(Grille& grille, int iteration) override;
};