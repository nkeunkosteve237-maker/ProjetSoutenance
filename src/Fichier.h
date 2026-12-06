#pragma once
#include <iostream> 
#include <string>
#include "Grille.h"
#include <fstream>

class Fichier{
    public:
        static Grille charger(const std::string& chemin) {
            std::ifstream fichier (chemin);
            if (!fichier.is_open()) {std::cerr<<"le fichier n'a pas pu être ouvert" <<std::endl;
            return Grille(0, 0);}
            int ligne;
            int colonne;
            std::vector<bool> etats;
            fichier >> ligne >> colonne;
            for(int i = 0; i<ligne*colonne; i++){
                int valeur;
                fichier >> valeur;
                if (valeur == 1){etats.push_back(true);}
                else{etats.push_back(false);}
            }
            Grille grille(ligne,colonne,etats); 
            return grille;
        }

        static void sauvegarder(const Grille& grille, const std::string& chemin) {
            std::ofstream fichier(chemin);
            if (!fichier.is_open()) {std::cerr<< "le fichier n'a pas pu être créé" <<std::endl;
                return;}
            fichier<< grille.getLignes() << " " << grille.getColonnes() << "\n";

            for (int i=0; i < grille.getLignes(); i++){
                for(int j=0; j< grille.getColonnes(); j++){
                    if(grille.getCellule(i, j).estVivant()){fichier<< 1 << " ";}
                    else{fichier<< 0 << " ";}
                    
                }
                fichier<< "\n";
            }
        }

        

};
