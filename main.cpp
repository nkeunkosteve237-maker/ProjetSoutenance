#include "Fichier.h"
#include "Regles.h"
#include "Affichage.h"
#include "Jeu.h"
#include "TestsUnitaires.h"
#include "ReglesConway.h"
#include <iostream>
#include <string>
#include <filesystem>

int main(int argc, char* argv[]) {
    // Mode test : ./jeu test
    if (argc >= 2 && std::string(argv[1]) == "test") {
        TestsUnitaires tests;
        bool toutEstBon = tests.lancerTous();
        return toutEstBon ? 0 : 1;
    }

    if (argc < 4) {
        std::cerr << "Usage : ./jeu <fichier> <console|graphique> <iterations>" << std::endl;
        std::cerr << "    ou : ./jeu test" << std::endl;
        return 1;
    }

    std::string chemin = argv[1];
    std::string mode = argv[2];
    int maxIterations;
    try {
        maxIterations = std::stoi(argv[3]);
    } catch (...) {
        std::cerr << "Le nombre d'iterations doit etre un nombre" << std::endl;
        return 1;
    }
    if (maxIterations <= 0) {
        std::cerr << "Le nombre d'iterations doit etre positif" << std::endl;
        return 1;
    }

    Grille grille = Fichier::charger(chemin);
    if (grille.getLignes() == 0) {
        return 1;
    }

    ReglesConway regle;

    Affichage* affichage;
<<<<<<< HEAD
if (mode == "console") {
    std::string dossier;
    std::cout << "veuillez choisir où enregistrer les générations : ";
    std::cin >> dossier;
    std::filesystem::create_directories(dossier);
    affichage = new VueConsole(dossier);
} else {
    affichage = new VueGraphique(grille.getLignes(), grille.getColonnes(), 20, 200);
}
=======
    if (mode == "console") {
        // dossier de sortie : <nom_du_fichier>_out (ex : glider.txt -> glider_out)
        std::string dossier = std::filesystem::path(chemin).stem().string() + "_out";
        std::filesystem::create_directories(dossier);
        affichage = new VueConsole(dossier);
    } else if (mode == "graphique") {
        affichage = new VueGraphique(grille.getLignes(), grille.getColonnes(), 20, 200);
    } else {
        std::cerr << "Mode inconnu : choisir console ou graphique" << std::endl;
        return 1;
    }
>>>>>>> cc5a87cf9551cae836cf2eb8c8b82d0f05cc5139

    Jeu jeu(grille, &regle);
    jeu.lancer(affichage, maxIterations);

    delete affichage;
    return 0;
}