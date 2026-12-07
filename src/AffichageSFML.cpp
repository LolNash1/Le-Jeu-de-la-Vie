#include "AffichageSFML.h"
#include "Grille.h"

#include <algorithm>
#include <string>

AffichageSFML::AffichageSFML(int lignes, int colonnes)
    : tailleCellule(20), delaiMs(200) {
    float largeur = colonnes * static_cast<float>(tailleCellule);
    float hauteur = lignes * static_cast<float>(tailleCellule);

    // Les grandes grilles restent visibles en entier dans la fenêtre.
    float zoom = std::min({1.0f, 960.0f / largeur, 720.0f / hauteur});
    unsigned int largeurFenetre = std::max(1u, static_cast<unsigned int>(largeur * zoom));
    unsigned int hauteurFenetre = std::max(1u, static_cast<unsigned int>(hauteur * zoom));

    fenetre.create(sf::VideoMode(largeurFenetre, hauteurFenetre),
                   "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
    fenetre.setView(sf::View(sf::FloatRect(0, 0, largeur, hauteur)));
}

bool AffichageSFML::estOuvert() {
    return fenetre.isOpen();
}

void AffichageSFML::afficher(Grille& grille, int iteration) {
    fenetre.setTitle("Jeu de la vie - Tour " + std::to_string(iteration));
    dessinerGrille(grille);
    attendreProchainTour();
}

void AffichageSFML::dessinerGrille(Grille& grille) {
    fenetre.clear(sf::Color::Black);

    sf::RectangleShape carre;
    carre.setSize(sf::Vector2f(tailleCellule - 1, tailleCellule - 1));
    carre.setFillColor(sf::Color::White);

    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (grille.getCellule(l, c).estVivante()) {
                carre.setPosition(c * static_cast<float>(tailleCellule),
                                  l * static_cast<float>(tailleCellule));
                fenetre.draw(carre);
            }
        }
    }
    fenetre.display();
}

void AffichageSFML::attendreProchainTour() {
    // Le clavier et la fermeture restent actifs entre deux tours.
    sf::Clock chrono;
    while (chrono.getElapsedTime().asMilliseconds() < delaiMs) {
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
                return;
            }

            if (evenement.type == sf::Event::KeyPressed) {
                if (evenement.key.code == sf::Keyboard::Up && delaiMs > 50) {
                    delaiMs -= 50;
                }
                if (evenement.key.code == sf::Keyboard::Down && delaiMs < 1000) {
                    delaiMs += 50;
                }
            }
        }
        sf::sleep(sf::milliseconds(10));
    }
}
