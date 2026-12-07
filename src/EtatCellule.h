#ifndef ETATCELLULE_H
#define ETATCELLULE_H

class EtatCellule {
public:
    // Constructeur : appelé automatiquement à la création d'un objet.
    EtatCellule();

    // Destructeur VIRTUEL : appelé automatiquement à la destruction.
    // "virtual" est indispensable dans une classe mère : sans lui, détruire un objet
    // fille à travers un pointeur de la classe mère ne détruirait que la partie mère
    // (mémoire non libérée : bug classique).
    virtual ~EtatCellule();

    // Méthode VIRTUELLE PURE ("= 0") : elle n'a pas de code ici.
    // Chaque classe fille DOIT fournir sa propre version.
    // "const" à la fin : cette méthode ne modifie pas l'objet.
    virtual bool estVivante() const = 0;
};

#endif