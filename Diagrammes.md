# Diagrammes UML - Le Jeu de la Vie

## 1. Diagramme de classes
```mermaid
classDiagram
    direction TB

    namespace Presentation {
        class Affichage {
            <<interface>>
            +afficher(const Grille& g, int iteration) void
            +estOuvert() bool
        }
        class AffichageSFML {
            -sf::RenderWindow fenetre
            -int tailleCellule
            -int delaiMs
            +AffichageSFML(int lignes, int colonnes)
            +afficher(const Grille& g, int iteration) void
            +estOuvert() bool
            -gererEvenements() void
            -dessiner(const Grille& g) void
        }
        class AffichageConsole {
            -string dossierSortie
            +AffichageConsole(string fichierEntree)
            +afficher(const Grille& g, int iteration) void
            +estOuvert() bool
        }
    }

    namespace Donnees {
        class GestionFichier {
            +lire(string chemin, bool torique) unique_ptr~Grille~
            +ecrire(const Grille& g, string chemin) void
        }
        class ErreurFichier {
            <<exception>>
            +ErreurFichier(string message)
        }
    }

    namespace Metier {
        class Jeu {
            -unique_ptr~Grille~ grille
            -unique_ptr~Regle~ regle
            -int iteration
            +Jeu(unique_ptr~Grille~ g, unique_ptr~Regle~ r)
            +lancer(Affichage& affichage, int iterationsMax) void
            +getGrille() const Grille&
            -iterationSuivante() bool
        }
        class Grille {
            <<abstract>>
            -int lignes
            -int colonnes
            -vector~Cellule~ cellules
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
            -const EtatCellule* etat
            +Cellule()
            +estVivante() bool
            +getEtat() const EtatCellule&
            +setEtat(const EtatCellule& e) void
        }
        class Regle {
            <<abstract>>
            +prochainEtat(const EtatCellule& actuel, int voisines)* const EtatCellule&
        }
        class RegleConway {
            +prochainEtat(const EtatCellule& actuel, int voisines) const EtatCellule&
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

    Jeu "1" *-- "1" Grille : possède
    Jeu "1" *-- "1" Regle : possède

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
    box Présentation
        participant A as AffichageConsole
    end
    box Métier
        participant J as Jeu
        participant G as Grille
        participant R as RegleConway
    end
    box Données
        participant F as GestionFichier
    end

    U->>M: ./main glider.txt console 50
    M->>F: lire("glider.txt")
    alt fichier introuvable ou format invalide
        F-->>M: throw ErreurFichier
        M-->>U: message d'erreur
    else fichier valide
        F->>G: créer Grille(5, 10) + états initiaux
        F-->>M: grille
        M->>J: Jeu(grille, make_unique RegleConway)
        M->>J: lancer(affichageConsole, 50)
        loop tant que t < 50 et que la grille change
            J->>A: afficher(grille, t)
            A->>F: ecrire(grille, "glider_out/iteration_t.txt")
            loop pour chaque cellule
                J->>G: compterVoisinesVivantes(l, c)
                G-->>J: n
                J->>R: prochainEtat(etat, n)
                R-->>J: unique_ptr nouvel état
            end
            J->>J: remplacer la grille par la nouvelle, t++
        end
        J-->>M: fin
        M-->>U: fichiers générés dans glider_out/
    end
```

## 3. Diagramme d'activité

```mermaid
flowchart TD
    start(( )) --> a1

    subgraph donnees[Données]
        a1(Lire le fichier d'entrée)
        d1{Fichier valide ?}
        c1(Écrire l'état t dans nom_out/)
    end

    subgraph metier[Métier]
        a2(Créer la grille et les cellules)
        mg{ }
        d2{Mode ?}
        mg2{ }
        a3(Calculer l'état t+1)
        a4(t = t + 1)
        d3{Grille stable ou t = max ?}
    end

    subgraph presentation[Présentation]
        err(Afficher une erreur)
        g1(Afficher l'état t dans la fenêtre)
        g2(Attendre le délai réglable)
    end

    a1 --> d1
    d1 -- non --> err --> fin1((( )))
    d1 -- oui --> a2
    a2 --> mg --> d2
    d2 -- console --> c1
    d2 -- graphique --> g1 --> g2
    c1 --> mg2
    g2 --> mg2
    mg2 --> a3 --> a4 --> d3
    d3 -- non --> mg
    d3 -- oui --> fin2((( )))
```
