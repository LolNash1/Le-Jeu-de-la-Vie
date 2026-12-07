#ifndef AFFICHAGECONSOLE_H
#define AFFICHAGECONSOLE_H

#include <string>
#include "Affichage.h"

class AffichageConsole : public Affichage
{
private:
    std::string dossierSortie;

public:
    AffichageConsole(std::string fichierEntree);
    void afficher(Grille& grille, int iteration) override;
    bool estOuvert() override;
};

#endif
