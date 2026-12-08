#include "AffichageSFML.h"
#include "EtatMort.h"
#include "EtatVivant.h"
#include "Grille.h"

#include <string>

AffichageSFML::AffichageSFML(int lignes, int colonnes)
    : tailleCellule(20), delaiMs(200)
{
    float cote = tailleCellule;
    float largeur = colonnes * cote;
    float hauteur = lignes * cote;

    // On réduit les grandes grilles pour les afficher en entier.
    float zoom = 1.0f;
    if (largeur > 960) {
        zoom = 960 / largeur;
    }
    if (hauteur * zoom > 720) {
        zoom = 720 / hauteur;
    }

    unsigned int largeurFenetre = largeur * zoom;
    unsigned int hauteurFenetre = hauteur * zoom;

    if (largeurFenetre == 0) {
        largeurFenetre = 1;
    }
    if (hauteurFenetre == 0) {
        hauteurFenetre = 1;
    }

    fenetre.create(sf::VideoMode(largeurFenetre, hauteurFenetre),
        "Jeu de la vie",
        sf::Style::Titlebar | sf::Style::Close);

    // On garde les coordonnées de la grille même si la fenêtre est plus petite.
    fenetre.setView(sf::View(sf::FloatRect(0, 0, largeur, hauteur)));
}

bool AffichageSFML::estOuvert()
{
    return fenetre.isOpen();
}

void AffichageSFML::choisirCellules(Grille& grille)
{
    fenetre.setTitle("Choisis les cellules avec la souris, puis appuie sur Entree");
    dessinerGrille(grille);

    while (fenetre.isOpen()) {
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
                return;
            }

            if (evenement.type == sf::Event::KeyPressed
                && evenement.key.code == sf::Keyboard::Enter) {
                return;
            }

            if (evenement.type != sf::Event::MouseButtonPressed
                || evenement.mouseButton.button != sf::Mouse::Left) {
                continue;
            }

            // On convertit le clic en coordonnées de grille, même si la fenêtre a été réduite.
            sf::Vector2i clic(evenement.mouseButton.x, evenement.mouseButton.y);
            sf::Vector2f position = fenetre.mapPixelToCoords(clic);
            int ligne = position.y / tailleCellule;
            int colonne = position.x / tailleCellule;

            if (ligne >= 0 && ligne < grille.getLignes()
                && colonne >= 0 && colonne < grille.getColonnes()) {
                Cellule& cellule = grille.getCellule(ligne, colonne);
                if (cellule.estVivante()) {
                    cellule.setEtat(EtatMort::instance());
                } else {
                    cellule.setEtat(EtatVivant::instance());
                }
                dessinerGrille(grille);
            }
        }
        sf::sleep(sf::milliseconds(10));
    }
}

void AffichageSFML::afficher(Grille& grille, int iteration)
{
    fenetre.setTitle("Jeu de la vie - Tour " + std::to_string(iteration));

    // Un tour à l'écran : dessiner, puis attendre en surveillant les événements.
    dessinerGrille(grille);
    attendreProchainTour();
}

void AffichageSFML::dessinerGrille(Grille& grille)
{
    fenetre.clear(sf::Color::Black);

    sf::RectangleShape carre;
    carre.setSize(sf::Vector2f(tailleCellule - 1, tailleCellule - 1));
    sf::Color gris(40, 45, 54);

    float cote = tailleCellule;
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            // Les cases grises rendent visibles les dimensions de toute la grille.
            if (grille.getCellule(ligne, colonne).estVivante()) {
                carre.setFillColor(sf::Color::White);
            } else {
                carre.setFillColor(gris);
            }
            carre.setPosition(colonne * cote, ligne * cote);
            fenetre.draw(carre);
        }
    }

    // On montre l'image après avoir dessiné toute la grille.
    fenetre.display();
}

void AffichageSFML::attendreProchainTour()
{
    // Le clavier et la fermeture restent actifs entre deux tours.
    sf::Clock chrono;

    while (chrono.getElapsedTime().asMilliseconds() < delaiMs) {
        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            // La croix permet de fermer même pendant l'attente entre deux tours.
            if (evenement.type == sf::Event::Closed) {
                fenetre.close();
                return;
            }

            if (evenement.type != sf::Event::KeyPressed) {
                continue;
            }

            // Plus le délai est court, plus le jeu avance vite.
            if (evenement.key.code == sf::Keyboard::Up && delaiMs > 50) {
                delaiMs -= 50;
            } else if (evenement.key.code == sf::Keyboard::Down && delaiMs < 1000) {
                delaiMs += 50;
            }
        }
        // Une courte pause évite de faire tourner la boucle d'attente en continu.
        sf::sleep(sf::milliseconds(10));
    }
}
