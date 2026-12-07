#ifndef ETATVIVANT_H
#define ETATVIVANT_H

#include "EtatCellule.h"

// ": public EtatCellule" = EtatVivant HÉRITE de EtatCellule.
class EtatVivant : public EtatCellule {
private:
    // Constructeur PRIVÉ : personne en dehors de la classe ne peut écrire "EtatVivant x;".
    // La seule façon d'obtenir un EtatVivant est d'appeler instance().
    EtatVivant();

public:
    virtual ~EtatVivant();            // destructeur virtuel (comme dans la classe mère)

    // Redéfinition de la méthode de la classe mère : un état vivant répond "vrai".
    bool estVivante() const;

    // Méthode STATIQUE : on l'appelle sur la classe (EtatVivant::instance()),
    // pas besoin d'un objet. Elle retourne une RÉFÉRENCE (&) vers l'unique objet,
    // "const" car personne n'a le droit de le modifier.
    static const EtatVivant& instance();
};

#endif
