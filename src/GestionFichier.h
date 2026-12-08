#ifndef GESTIONFICHIER_H
#define GESTIONFICHIER_H

#include <string>
#include "Grille.h"

class GestionFichier
{
public:
    // Le code qui appelle lire doit libérer la grille avec delete.
    static Grille* lire(std::string chemin, bool torique);
    static void ecrire(Grille& grille, std::string chemin);
};

#endif
    