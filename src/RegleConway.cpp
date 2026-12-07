#include "RegleConway.h"
#include "EtatVivant.h"
#include "EtatMort.h"

RegleConway::RegleConway() {
}

EtatCellule& RegleConway::prochainEtat(EtatCellule& etatActuel,
                                     int voisinesVivantes) {
    static EtatVivant etatVivant;
    static EtatMort etatMort;

    if (voisinesVivantes == 3) {
        return etatVivant;
    }

    if (voisinesVivantes == 2) {
        return etatActuel;
    }

    return etatMort;
}