/* 
#include <iostream>
#include "Cellule.h"
#include "EtatsVivant.h"
#include "EtatsMort.h"
#include "ReglesConway.h"


int main() {
    Cellule c(EtatsMort::instance());
    std::cout << c.estVivant() << std::endl;
    std::cout << c.getEtat().symbole() << std::endl;
    c.setEtat(EtatsVivant::instance());
    std::cout << c.estObstacle() << std::endl;
    bool memeObjet = (&EtatsVivant::instance() == &EtatsVivant::instance());
     std::cout << memeObjet << std::endl;
     ReglesConway regle; 
     const Etats& resultat = regle.etatSuivant(3, EtatsMort::instance());
    std::cout << resultat.symbole() << std::endl;
    std::cout << "a) morte, 3 voisins : "
          << regle.etatSuivant(3, EtatsMort::instance()).symbole() << std::endl;
     return 0;
}
     */
 #include <iostream>
#include "Grille.h"
#include "EtatsVivant.h"
#include "ReglesConway.h"

// Affiche la grille : un symbole par cellule, une ligne de texte par ligne de grille
void afficher(const Grille& g) {
    for (int l = 0; l < g.getLignes(); l++) {
        for (int c = 0; c < g.getColonnes(); c++) {
            std::cout << g.getCellule(l, c).getEtat().symbole() << ' ';
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;   // ligne vide entre deux générations
}

int main() {
    Grille g(5, 5);                                       // grille 5 x 5, toute morte
    g.getCellule(2, 1).setEtat(EtatsVivant::instance());  // le clignotant :
    g.getCellule(2, 2).setEtat(EtatsVivant::instance());  // 3 cellules vivantes
    g.getCellule(2, 3).setEtat(EtatsVivant::instance());  // sur la ligne 2

    ReglesConway regle;

    std::cout << "Generation 0 :" << std::endl;
    afficher(g);

    g.calculerGenerationSuivante(regle);
    std::cout << "Generation 1 :" << std::endl;
    afficher(g);

    g.calculerGenerationSuivante(regle);
    std::cout << "Generation 2 :" << std::endl;
    afficher(g);

    return 0;
}