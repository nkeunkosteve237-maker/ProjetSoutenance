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
            if (!(fichier >> ligne >> colonne) || ligne <= 0 || colonne <= 0) {
                std::cerr << "taille de grille invalide dans le fichier" << std::endl;
                return Grille(0, 0);
            }
            for(int i = 0; i<ligne*colonne; i++){
                int valeur = 0;
                if (!(fichier >> valeur)) {
                    std::cerr << "il manque des cellules dans le fichier" << std::endl;
                    return Grille(0, 0);
                }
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
