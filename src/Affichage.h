#ifndef AFFICHAGE_H
#define AFFICHAGE_H

class Grille;

class Affichage {
public:
    Affichage();
    virtual ~Affichage();

    virtual void afficher(Grille& grille, int iteration) = 0;
    virtual bool estOuvert() = 0;
};

#endif
