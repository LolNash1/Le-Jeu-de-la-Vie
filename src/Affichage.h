#pragma once

class Grille;

class Affichage {
public:
    Affichage();
    virtual ~Affichage();

    virtual void afficher(Grille& grille, int iteration) = 0;
    virtual bool estOuvert() = 0;
};