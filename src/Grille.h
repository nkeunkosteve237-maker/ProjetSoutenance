#pragma once 
#include "Cellule.h"
#include "EtatsVivant.h"
#include "EtatsMort.h"
#include "Regles.h"
#include<vector>
using namespace std;


class Grille {
    private: 
    int lignes; 
    int colonnes; 
    vector<Cellule> cellules;

    public:
    Grille(int l, int c)
        : lignes(l), colonnes(c), cellules(l*c, Cellule(EtatsMort::instance())) {}

    Grille(int l, int c, const std::vector<bool>& etats):lignes(l), colonnes(c) {
        for(int i = 0; i<l*c; i++){
            if(etats[i]){cellules.push_back(Cellule(EtatsVivant::instance()));}
            else{cellules.push_back(Cellule(EtatsMort::instance()));}
        }    
    }

    int getLignes() const {
        return lignes;
    }
    int getColonnes() const {
        return colonnes;
    }

    Cellule& getCellule(int l, int c) {
        return cellules[l*colonnes+c];
    }
    const Cellule& getCellule(int l, int c) const {
        return cellules[l*colonnes+c];
    }

    int compterVoisinVivant(int l, int c) const {
        int total = 0;
        for(int dl =-1 ; dl <= 1; dl++){
            for (int dc = -1; dc <= 1; dc++){
                if(dl ==0 && dc == 0) continue ;

                int vl = l + dl; 
                int vc = c + dc;

                if (vl < 0 || vl >= lignes || vc <0 || vc >= colonnes) continue;
                if(getCellule(vl,vc).estVivant()) total++;
            }

        }
         return total;
    }

    bool calculerGenerationSuivante(const Regles& regles){
        vector<const Etats*> nouveaux(cellules.size());

        for (int l = 0; l <lignes ; l++){
            for(int c = 0; c < colonnes; c++){
            int n = compterVoisinVivant(l,c);
            const Etats& actuel = getCellule(l,c).getEtat();
            nouveaux[l*colonnes + c] = &regles.etatSuivant(n,actuel);

            }
        }

        bool aChange = false;
         for (int i = 0; i < (int)cellules.size(); i++) {
        if (&cellules[i].getEtat() != nouveaux[i]) aChange = true;   
        cellules[i].setEtat(*nouveaux[i]);                          
    }
    return aChange;

    }


   
};