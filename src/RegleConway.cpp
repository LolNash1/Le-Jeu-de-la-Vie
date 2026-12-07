#include "RegleConway.h"
#include "EtatVivant.h"
#include "EtatMort.h"

RegleConway::RegleConway() {
}

EtatCellule& RegleConway::prochainEtat(EtatCellule& etatActuel,
                                     int nbVoisinsVivants) {
    if (nbVoisinsVivants == 3) {
        return EtatVivant::instance();
    }

    // Avec deux voisines, une cellule garde son état, même si elle est morte.
    if (nbVoisinsVivants == 2) {
        return etatActuel;
    }

    return EtatMort::instance();
}
