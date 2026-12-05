#pragma once
#include "Grille.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class Affichage {
    public:
        virtual ~Affichage() = default;
        virtual void afficher(const Grille& grille , int iteration) = 0;
        virtual void terminer()  = 0;
        virtual bool estActif() const {return true;}
};

class VueConsole : public Affichage {
    private:
        std::string dossierSortie; 
    public:
        VueConsole(const std::string& dossierSortie) : dossierSortie (dossierSortie) {}
        
        void afficher(const Grille& grille , int iteration) override {}

        void terminer () override {
            std::cout << "finie" << std::endl;
        }
};


class VueGraphique : public Affichage {
    private:
        int tailleCellule;
        int tempsIteration;
        bool enPause;
        sf::RenderWindow fenetre;

        void gererEvenements() {}
        void dessiner (const Grille& grille) {}
        void mettreAJourTitre(int iteration) {}

    public:
        VueGraphique(int ligne, int colonne, int tailleCellule, int tempsIteration) : tailleCellule(tailleCellule), tempsIteration(tempsIteration), enPause(false), fenetre(sf::VideoMode(colonne * tailleCellule, ligne * tailleCellule), "Jeu de la vie") {}

        void afficher (const Grille& grille, int iteration) override {}

        bool estActif() const override {return fenetre.isOpen();}

        void terminer() override {}
        
};