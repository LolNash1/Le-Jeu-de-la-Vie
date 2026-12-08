#include "AffichageConsole.h"
#include "AffichageSFML.h"
#include "EtatVivant.h"
#include "GestionFichier.h"
#include "GrilleBornee.h"
#include "GrilleTorique.h"
#include "Jeu.h"
#include "RegleConway.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// Cette fonction vérifie les nombres saisis au clavier ou donnés dans la commande.
static int entierPositif(std::string texte)
{
    // On lit le texte comme dans un fichier, avec >>.
    std::istringstream saisie(texte);
    int nombre = 0;
    char surplus;

    // Le caractère en trop permet de refuser des réponses comme 20abc ou 2.5.
    if (!(saisie >> nombre) || nombre <= 0 || (saisie >> surplus)) {
        throw std::invalid_argument("Entre un entier positif.");
    }
    return nombre;
}

// getline lit la réponse entière. Une ligne vide permet de garder le choix par défaut.
static std::string demander(std::string question)
{
    std::cout << question;
    std::string reponse;
    std::getline(std::cin, reponse);
    return reponse;
}

// Ce motif sert quand le joueur lance ./main sans fichier.
static void placerMotif(Grille& grille)
{
    int hauteur = grille.getLignes();
    int largeur = grille.getColonnes();
    EtatVivant& vivant = EtatVivant::instance();

    // On place un planeur au milieu si la grille est assez grande.
    if (hauteur >= 3 && largeur >= 3) {
        int ligne = (hauteur - 3) / 2;
        int colonne = (largeur - 3) / 2;
        grille.getCellule(ligne, colonne + 1).setEtat(vivant);
        grille.getCellule(ligne + 1, colonne + 2).setEtat(vivant);
        grille.getCellule(ligne + 2, colonne).setEtat(vivant);
        grille.getCellule(ligne + 2, colonne + 1).setEtat(vivant);
        grille.getCellule(ligne + 2, colonne + 2).setEtat(vivant);
    } else {
        // Quand le planeur ne tient pas, on place une seule cellule au milieu.
        grille.getCellule(hauteur / 2, largeur / 2).setEtat(vivant);
    }
}

// argc compte les arguments. argv[0] est le programme et argv[1] le premier choix.
int main(int argc, char* argv[])
{
    if (argc != 1 && (argc < 3 || argc > 5)) {
        std::cerr << "Usage : ./main fichier.txt console|graphique "
            "[iterations] [--torique]\n";
        return 1;
    }

    // Le pointeur est vide tant qu'aucune grille n'a été créée.
    Grille* grille = nullptr;
    int resultat = 0;

    try {
        std::string fichier;
        std::string mode = "graphique";
        // La limite reste à 50 si le joueur ne la précise pas.
        int iterations = 50;
        bool choisirDepart = false;

        // Sans fichier, on choisit les dimensions, les bords et les cellules de départ.
        if (argc == 1) {
            int largeur = entierPositif(demander("Largeur (nombre de colonnes) : "));
            int hauteur = entierPositif(demander("Hauteur (nombre de lignes) : "));

            std::string reponse = demander("Nombre maximum d'iterations [50] : ");
            if (!reponse.empty()) {
                iterations = entierPositif(reponse);
            }

            std::string bords = demander("Bords : 1 = bornes [defaut], 2 = reliees (torique) : ");
            if (bords.empty() || bords == "1") {
                grille = new GrilleBornee(hauteur, largeur);
            } else if (bords == "2") {
                grille = new GrilleTorique(hauteur, largeur);
            } else {
                throw std::invalid_argument("Choisis 1 ou 2 pour les bords.");
            }

            std::string depart = demander("Depart : 1 = planeur [defaut], 2 = choisir les cellules : ");
            if (depart.empty() || depart == "1") {
                placerMotif(*grille);
            } else if (depart == "2") {
                choisirDepart = true;
            } else {
                throw std::invalid_argument("Choisis 1 ou 2 pour le depart.");
            }
        } else {
            // Avec un fichier, on reprend les choix de la commande.
            fichier = argv[1];
            mode = argv[2];

            if (mode != "console" && mode != "graphique") {
                throw std::invalid_argument("Choisis console ou graphique.");
            }

            // Après le mode, on peut donner le nombre de tours, puis --torique.
            bool torique = false;
            if (argc >= 4) {
                std::string option = argv[3];
                if (option == "--torique") {
                    torique = true;
                } else {
                    iterations = entierPositif(option);
                }
            }

            if (argc == 5) {
                if (torique || std::string(argv[4]) != "--torique") {
                    throw std::invalid_argument("Argument inconnu.");
                }
                torique = true;
            }

            // lire crée la grille et donne son adresse à main.
            grille = GestionFichier::lire(fichier, torique);
        }

        // Le même jeu fonctionne avec l'affichage console ou la fenêtre.
        RegleConway regle;
        // *grille donne l'objet à Jeu, qui le réutilise par référence.
        Jeu jeu(*grille, regle);

        if (mode == "console") {
            AffichageConsole affichage(fichier);
            jeu.lancer(affichage, iterations);
        } else {
            AffichageSFML affichage(grille->getLignes(), grille->getColonnes());
            if (choisirDepart) {
                affichage.choisirCellules(*grille);
            }
            jeu.lancer(affichage, iterations);
        }
    } catch (const std::exception& erreur) {
        // On affiche le message de l'erreur de saisie, de lecture ou d'affichage.
        std::cerr << erreur.what() << '\n';
        resultat = 1;
    }

    // Le main est responsable de la grille, même si le jeu a échoué.
    delete grille;
    return resultat;
}
