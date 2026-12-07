# Diagrammes UML - Le Jeu de la Vie

## 1. Diagramme de classes
```mermaid
classDiagram
    direction TB

    namespace Presentation {
        class Affichage {
            <<interface>>
            +afficher(Grille& g, int iteration) void
            +estOuvert() bool
        }
        class AffichageSFML {
            -sf::RenderWindow fenetre
            -int tailleCellule
            -int delaiMs
            -dessinerGrille(Grille& grille) void
            -attendreProchainTour() void
            +AffichageSFML(int lignes, int colonnes)
            +afficher(Grille& g, int iteration) void
            +estOuvert() bool
        }
        class AffichageConsole {
            -string dossierSortie
            +AffichageConsole(string fichierEntree)
            +afficher(Grille& g, int iteration) void
            +estOuvert() bool
        }
    }

    namespace Donnees {
        class GestionFichier {
            +lire(string chemin, bool torique) Grille*
            +ecrire(Grille& g, string chemin) void
        }
        class ErreurFichier {
            <<exception>>
            +ErreurFichier(string message)
        }
    }

    namespace Metier {
        class Jeu {
            -Grille& grille
            -Regle& regle
            -int iteration
            +Jeu(Grille& g, Regle& r)
            +lancer(Affichage& affichage, int iterationsMax) void
            +getGrille() Grille&
            -iterationSuivante() bool
        }
        class Grille {
            <<abstract>>
            -int lignes
            -int colonnes
            -vector~vector~Cellule~~ cellules
            +Grille(int lignes, int colonnes)
            +getCellule(int l, int c) Cellule&
            +compterVoisinesVivantes(int l, int c)* int
            +getLignes() int
            +getColonnes() int
            +estEgale(const Grille& autre) bool
        }
        class GrilleBornee {
            +compterVoisinesVivantes(int l, int c) int
        }
        class GrilleTorique {
            +compterVoisinesVivantes(int l, int c) int
        }
        class Cellule {
            -EtatCellule* etat
            +Cellule()
            +estVivante() bool
            +getEtat() EtatCellule&
            +setEtat(EtatCellule& e) void
        }
        class Regle {
            <<abstract>>
            +prochainEtat(EtatCellule& actuel, int voisines)* EtatCellule&
        }
        class RegleConway {
            +prochainEtat(EtatCellule& actuel, int voisines) EtatCellule&
        }
        class EtatCellule {
            <<abstract>>
            +estVivante()* bool
        }
        class EtatVivant {
            +estVivante() bool
        }
        class EtatMort {
            +estVivante() bool
        }
    }

    Affichage <|.. AffichageSFML
    Affichage <|.. AffichageConsole
    AffichageConsole ..> GestionFichier : écrit avec
    Affichage ..> Grille : lit
    Jeu ..> Affichage : utilise

    GestionFichier ..> ErreurFichier : lève
    GestionFichier ..> Grille : crée

    Jeu --> Grille : modifie
    Jeu --> Regle : utilise

    Grille <|-- GrilleBornee
    Grille <|-- GrilleTorique
    Grille "1" *-- "n" Cellule : contient

    Cellule "1" o-- "1" EtatCellule : état (partagé)

    Regle <|-- RegleConway
    RegleConway ..> EtatCellule : retourne

    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
```
## 2. Diagramme de séquence

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as main
    participant F as GestionFichier
    participant J as Jeu
    participant G as Grille
    participant R as RegleConway
    participant A as AffichageConsole

    U->>M: ./main exemples/planeur.txt console 4
    M->>F: lire("exemples/planeur.txt", false)
    alt fichier absent ou invalide
        F-->>M: ErreurFichier
        M-->>U: message d'erreur
    else fichier valide
        F->>G: créer la grille et lire les cellules
        F-->>M: grille initiale
        M->>J: créer le jeu avec la grille et RegleConway
        M->>J: lancer(affichage, 4)
        J->>A: afficher(grille, 0)
        loop tant que la limite est disponible et que le jeu continue
            loop pour chaque cellule
                J->>G: compterVoisinesVivantes(l, c)
                G-->>J: nombre de voisines vivantes
                J->>R: prochainEtat(etat, voisines)
                R-->>J: référence vers le prochain état
            end
            J->>G: appliquer tous les états calculés
            J->>A: afficher(grille, iteration)
            A->>F: écrire planeur_out/iteration_N.txt
        end
        J-->>M: fin
        M->>G: delete grille
    end
```

## 3. Diagramme d'activité

```mermaid
flowchart TD
    debut([Démarrer]) --> fichier[Lire le fichier de départ]
    fichier --> valide{Fichier valide ?}
    valide -- Non --> erreur[Afficher le message d'erreur]
    erreur --> fin([Fin])
    valide -- Oui --> mode{Mode choisi ?}
    mode -- Graphique --> initiale[Afficher la grille initiale]
    mode -- Console --> calcul
    initiale --> ouverte{Fenêtre ouverte ?}
    ouverte -- Non --> fin
    ouverte -- Oui --> calcul[Calculer les prochains états avant de modifier la grille]
    calcul --> appliquer[Appliquer les états et avancer d'un tour]
    appliquer --> sortie{Mode choisi ?}
    sortie -- Console --> ecrire[Écrire le fichier de cette itération]
    sortie -- Graphique --> afficher[Afficher la grille et attendre le délai réglable]
    ecrire --> arret
    afficher --> arret{Grille stable, limite atteinte ou fenêtre fermée ?}
    arret -- Oui --> fin
    arret -- Non --> calcul
```
