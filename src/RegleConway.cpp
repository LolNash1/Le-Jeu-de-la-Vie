#include "RegleConway.h"
#include "EtatVivant.h"
#include "EtatMort.h"

RegleConway::RegleConway()
{
}

EtatCellule& RegleConway::prochainEtat(EtatCellule& etatActuel,
    int nbVoisinsVivants)
{
    // Avec trois voisines, une cellule morte naît et une cellule vivante survit.
    if (nbVoisinsVivants == 3) {
        return EtatVivant::instance();
    }

    // Avec deux voisines, une cellule garde son état, même si elle est morte.
    if (nbVoisinsVivants == 2) {
        return etatActuel;
    }

    // Dans les autres cas, l'état du prochain tour est mort.
    return EtatMort::instance();
}
