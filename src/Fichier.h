#pragma once 
#include <string>
#include "Grille.h"

class Fichier{
    public:
        static Grille charger(const std::string& chemin) {}
        static void sauvegarder(const Grille& grille, const std::string& chemin) {}

}; 