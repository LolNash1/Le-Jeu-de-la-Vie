#include "AffichageSFML.h"
#include "Grille.h"

#include <string>

AffichageSFML::AffichageSFML(int lignes, int colonnes)
    : tailleCellule(20), delaiMs(200) {
    fenetre.create(sf::VideoMode(colonnes * tailleCellule, lignes * tailleCellule),
                   "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
}

bool AffichageSFML::estOuvert() {
    return fenetre.isOpen();
}

void AffichageSFML::afficher(Grille& grille, int iteration) {
    fenetre.setTitle("Jeu de la vie - Tour " + std::to_string(iteration));
    fenetre.clear(sf::Color::Black);

    sf::RectangleShape carre;
    carre.setSize(sf::Vector2f(tailleCellule - 1, tailleCellule - 1));
    carre.setFillColor(sf::Color::White);

    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (grille.getCellule(l, c).estVivante()) {
                carre.setPosition(c * tailleCellule, l * tailleCellule);
                fenetre.draw(carre);
            }
        }
    }
    fenetre.display();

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
