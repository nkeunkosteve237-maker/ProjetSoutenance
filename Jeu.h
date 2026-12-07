#pragma once
#include "Grille.h"
#include "Regles.h"
#include "Affichage.h"

class Jeu {
    private:
        int iteration =0;
        Grille grille;
        Regles* regle;
    
    public:

        Jeu(Grille grilleInitiale, Regles* regle): grille(grilleInitiale), regle(regle){}
        // renvoie true si la grille a change, false si elle est stable
        bool iterer(){bool aChange = grille.calculerGenerationSuivante(*regle);
            iteration++;
            return aChange;
        }

        int getIteration() const{return iteration;}

        Grille getGrille() const{return grille;}

        void lancer(Affichage* affichage, int maxIterations) {
<<<<<<< HEAD
            while (iteration <= maxIterations && affichage->estActif()) {
=======
            bool aChange = true;
            while (iteration < maxIterations && affichage->estActif() && aChange) {
>>>>>>> cc5a87cf9551cae836cf2eb8c8b82d0f05cc5139
                affichage->afficher(grille, iteration);
                if (!affichage->estEnPause()) {
                    aChange = iterer();
                }
            }
            affichage->terminer();
        }
};