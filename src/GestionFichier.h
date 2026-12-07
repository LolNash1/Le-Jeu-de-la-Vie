#ifndef GESTIONFICHIER_H
#define GESTIONFICHIER_H

#include <memory>
#include <string>
#include "Grille.h"

class GestionFichier {
public:
    static std::unique_ptr<Grille> lire(std::string chemin, bool torique);
    static void ecrire(Grille& grille, std::string chemin);
};

#endif
