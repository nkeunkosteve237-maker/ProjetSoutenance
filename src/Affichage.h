#pragma once
#include "Grille.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include "Fichier.h"

class Affichage {
    public:
        virtual ~Affichage() = default;
        virtual void afficher(const Grille& grille , int iteration) = 0;
        virtual void terminer()  = 0;
        virtual bool estActif() const {return true;}
        virtual bool estEnPause() const {return false;}
};


class VueConsole : public Affichage {
    private:
        std::string dossierSortie; 
    public:
        VueConsole(const std::string& dossierSortie) : dossierSortie (dossierSortie) {}
        
        void afficher(const Grille& grille , int iteration) override {
            std::string chemin = dossierSortie + "/" + "iteration_" + std::to_string(iteration) + ".txt";
            Fichier::sauvegarder(grille, chemin);
            std::cout<< chemin << std::endl;
        }

        void terminer () override {
            std::cout << "finie" << std::endl;
        }
};


class VueGraphique : public Affichage {
    private:
        int tailleCellule;
        int tempsIteration;
        bool enPause = false;
        sf::RenderWindow fenetre;

        void gererEvenements() {
            sf::Event evenement;
            while(fenetre.pollEvent(evenement)){
                if(evenement.type == sf::Event::Closed){fenetre.close();}
                if(evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::Space){enPause = !enPause;}
            }
        }


        void dessiner (const Grille& grille) {
            fenetre.clear();
            sf::RectangleShape carre(sf::Vector2f(tailleCellule, tailleCellule));
            carre.setFillColor(sf::Color::Green);
            for(int i = 0; i<grille.getLignes(); i++){
                for(int j = 0; j<grille.getColonnes(); j++){
                    if(grille.getCellule(i,j).estVivant()){carre.setPosition(j * tailleCellule, i * tailleCellule);
                    fenetre.draw(carre);}
                }
            }
            fenetre.display();
        }

        void mettreAJourTitre(int iteration) {
            fenetre.setTitle("Jeu de la vie - Generation " + std::to_string(iteration));
        }

    public:
        VueGraphique(int ligne, int colonne, int tailleCellule, int tempsIteration) : tailleCellule(tailleCellule), tempsIteration(tempsIteration), enPause(false), fenetre(sf::VideoMode(colonne * tailleCellule, ligne * tailleCellule), "Jeu de la vie") {}

        void afficher (const Grille& grille, int iteration) override {
            gererEvenements();
            mettreAJourTitre(iteration);
            dessiner(grille);
            sf::sleep(sf::milliseconds(tempsIteration));
        }

        bool estActif() const override {return fenetre.isOpen();}

        bool estEnPause() const override {return enPause;}

        void terminer() override {}
        
};