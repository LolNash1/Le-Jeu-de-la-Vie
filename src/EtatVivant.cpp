#include "EtatVivant.h"
#include <iostream>

// Constructeur (privé). Le constructeur de EtatCellule est appelé AUTOMATIQUEMENT juste
// avant ce code : on le voit dans les messages ("Construction de EtatCellule" apparaît d'abord).
EtatVivant::EtatVivant() {
    std::cout << "Construction de EtatVivant (instance unique)" << std::endl;
}

// Destructeur : appelé à la fin du programme (l'objet statique est détruit en dernier).
// Le destructeur de la classe mère est appelé automatiquement APRÈS celui-ci.
EtatVivant::~EtatVivant() {
    std::cout << "Destruction de EtatVivant" << std::endl;
}

// Un état "vivant" est toujours vivant.
bool EtatVivant::estVivante() const {
    return true;
}

// Retourne l'unique EtatVivant du programme.
const EtatVivant& EtatVivant::instance() {
    // "static" local : la variable n'est créée qu'au PREMIER appel de la fonction,
    // puis elle reste en vie jusqu'à la fin du programme. Les appels suivants
    // retrouvent le même objet (le constructeur n'est pas rappelé).
    static EtatVivant unique;
    return unique;