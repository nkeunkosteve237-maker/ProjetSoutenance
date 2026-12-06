#include once
class Jeu {
    private:
        int iteration =0;
        Grille grille;
        Regles* regle;
    
    public:

        Jeu(Grille grilleInitiale, Regles* regle): grille(grilleInitiale), regle(regle){}
        void iterer(){grille.calculerGenerationSuivante(*regle);
            iteration++;
        }

        int getIteration() const{return iteration;}

        Grille getGrille() const{return grille;}

        void lancer(Affichage* affichage, int maxIterations) {
            while (iteration < maxIterations && affichage->estActif()) {
                affichage->afficher(grille, iteration);
                iterer();
            }
            affichage->terminer();
        }
};