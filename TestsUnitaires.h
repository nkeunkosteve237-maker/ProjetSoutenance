#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include "Grille.h"
#include "ReglesConway.h"
#include "EtatsVivant.h"
#include "EtatsMort.h"
#include "Affichage.h"
#include "Fichier.h"
#include "Jeu.h"

// Tests unitaires du jeu de la vie.
// Lancement : ./jeu test
class TestsUnitaires {
    private:
        int nbReussis = 0;
        int nbEchoues = 0;

        // Affiche [OK] ou [ECHEC] pour un test et compte le resultat
        void verifier(bool condition, const std::string& nomTest) {
            if (condition) {
                std::cout << "[OK]    " << nomTest << std::endl;
                nbReussis++;
            } else {
                std::cout << "[ECHEC] " << nomTest << std::endl;
                nbEchoues++;
            }
        }

        // Cree une grille a partir d'une liste de 0 et de 1 (lue ligne par ligne)
        static Grille creerGrille(int lignes, int colonnes, const std::vector<int>& valeurs) {
            std::vector<bool> etats;
            for (int i = 0; i < (int)valeurs.size(); i++) {
                etats.push_back(valeurs[i] == 1);
            }
            return Grille(lignes, colonnes, etats);
        }

        // Compare deux grilles case par case
        static bool grillesIdentiques(const Grille& a, const Grille& b) {
            if (a.getLignes() != b.getLignes() || a.getColonnes() != b.getColonnes()) {
                return false;
            }
            for (int l = 0; l < a.getLignes(); l++) {
                for (int c = 0; c < a.getColonnes(); c++) {
                    if (a.getCellule(l, c).estVivant() != b.getCellule(l, c).estVivant()) {
                        return false;
                    }
                }
            }
            return true;
        }

    public:
        // ===== Fonction demandee par l'enonce =====
        // Part de grilleDepart, fait nbIterations iterations,
        // et verifie que le resultat est egal a grilleAttendue.
        static bool testerGrille(const Grille& grilleDepart, int nbIterations, const Grille& grilleAttendue) {
            ReglesConway regle;
            Jeu jeu(grilleDepart, &regle);
            for (int i = 0; i < nbIterations; i++) {
                jeu.iterer();
            }
            return grillesIdentiques(jeu.getGrille(), grilleAttendue);
        }

        // ----- 1. Tests des regles de Conway (une seule cellule) -----
        void testerRegles() {
            ReglesConway regle;
            const Etats& mort = EtatsMort::instance();
            const Etats& vivant = EtatsVivant::instance();

            verifier(regle.etatSuivant(3, mort).estVivant() == true,    "Regle : morte + 3 voisines -> naissance");
            verifier(regle.etatSuivant(2, mort).estVivant() == false,   "Regle : morte + 2 voisines -> reste morte");
            verifier(regle.etatSuivant(2, vivant).estVivant() == true,  "Regle : vivante + 2 voisines -> survit");
            verifier(regle.etatSuivant(3, vivant).estVivant() == true,  "Regle : vivante + 3 voisines -> survit");
            verifier(regle.etatSuivant(1, vivant).estVivant() == false, "Regle : vivante + 1 voisine -> meurt (isolement)");
            verifier(regle.etatSuivant(4, vivant).estVivant() == false, "Regle : vivante + 4 voisines -> meurt (surpopulation)");
        }

        // ----- 2. Tests du comptage des voisins -----
        void testerVoisins() {
            // Clignotant horizontal au milieu
            Grille g = creerGrille(5, 5, {
                0, 0, 0, 0, 0,
                0, 0, 0, 0, 0,
                0, 1, 1, 1, 0,
                0, 0, 0, 0, 0,
                0, 0, 0, 0, 0
            });
            verifier(g.compterVoisinVivant(2, 2) == 2, "Voisins : centre du clignotant -> 2");
            verifier(g.compterVoisinVivant(1, 2) == 3, "Voisins : case au-dessus du centre -> 3");
            verifier(g.compterVoisinVivant(0, 0) == 0, "Voisins : coin vide -> 0");

            // Grille pleine 3x3 : un coin n'a que 3 voisins (bordure)
            Grille pleine = creerGrille(3, 3, {
                1, 1, 1,
                1, 1, 1,
                1, 1, 1
            });
            verifier(pleine.compterVoisinVivant(0, 0) == 3, "Voisins : coin d'une grille pleine -> 3 (bordure)");
            verifier(pleine.compterVoisinVivant(1, 1) == 8, "Voisins : centre d'une grille pleine -> 8");
        }

        // ----- 3. Tests de la grille apres n iterations (avec testerGrille) -----
        void testerIterations() {
            // Cellule seule : elle meurt
            Grille seule = creerGrille(3, 3, {
                0, 0, 0,
                0, 1, 0,
                0, 0, 0
            });
            Grille toutMort = creerGrille(3, 3, {
                0, 0, 0,
                0, 0, 0,
                0, 0, 0
            });
            verifier(testerGrille(seule, 1, toutMort), "Iterations : cellule seule morte apres 1 iteration");

            // Naissance : la case du centre a 3 voisines, elle nait
            Grille naissance = creerGrille(3, 3, {
                1, 0, 1,
                0, 0, 0,
                1, 0, 0
            });
            Grille naissanceAttendue = creerGrille(3, 3, {
                0, 0, 0,
                0, 1, 0,
                0, 0, 0
            });
            verifier(testerGrille(naissance, 1, naissanceAttendue), "Iterations : naissance au centre apres 1 iteration");

            // Grille vide : reste vide
            verifier(testerGrille(toutMort, 10, toutMort), "Iterations : grille vide reste vide apres 10 iterations");

            // Bloc 2x2 : ne bouge jamais
            Grille bloc = creerGrille(4, 4, {
                0, 0, 0, 0,
                0, 1, 1, 0,
                0, 1, 1, 0,
                0, 0, 0, 0
            });
            verifier(testerGrille(bloc, 5, bloc), "Iterations : bloc identique apres 5 iterations");

            // Clignotant : horizontal -> vertical -> horizontal
            Grille horizontal = creerGrille(5, 5, {
                0, 0, 0, 0, 0,
                0, 0, 0, 0, 0,
                0, 1, 1, 1, 0,
                0, 0, 0, 0, 0,
                0, 0, 0, 0, 0
            });
            Grille vertical = creerGrille(5, 5, {
                0, 0, 0, 0, 0,
                0, 0, 1, 0, 0,
                0, 0, 1, 0, 0,
                0, 0, 1, 0, 0,
                0, 0, 0, 0, 0
            });
            verifier(testerGrille(horizontal, 1, vertical),   "Iterations : clignotant vertical apres 1 iteration");
            verifier(testerGrille(horizontal, 2, horizontal), "Iterations : clignotant horizontal apres 2 iterations");

            // Planeur : apres 4 iterations il a avance d'une case en bas a droite
            Grille planeur = creerGrille(6, 6, {
                0, 1, 0, 0, 0, 0,
                0, 0, 1, 0, 0, 0,
                1, 1, 1, 0, 0, 0,
                0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0
            });
            Grille planeurDeplace = creerGrille(6, 6, {
                0, 0, 0, 0, 0, 0,
                0, 0, 1, 0, 0, 0,
                0, 0, 0, 1, 0, 0,
                0, 1, 1, 1, 0, 0,
                0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0
            });
            verifier(testerGrille(planeur, 4, planeurDeplace), "Iterations : planeur deplace apres 4 iterations");
        }

        // ----- 4. Test du compteur d'iterations de Jeu -----
        void testerCompteurJeu() {
            ReglesConway regle;
            Jeu jeu(Grille(3, 3), &regle);
            verifier(jeu.getIteration() == 0, "Jeu : 0 iteration au depart");
            jeu.iterer();
            jeu.iterer();
            jeu.iterer();
            verifier(jeu.getIteration() == 3, "Jeu : 3 iterations apres 3 appels a iterer()");
        }

        // ----- 5. Test de la sauvegarde et du chargement d'un fichier -----
        void testerFichier() {
            Grille g = creerGrille(2, 3, {
                1, 0, 1,
                0, 1, 0
            });
            std::string chemin = "test_temporaire.txt";
            Fichier::sauvegarder(g, chemin);
            Grille relue = Fichier::charger(chemin);
            std::remove(chemin.c_str());   // on supprime le fichier de test

            verifier(grillesIdentiques(g, relue), "Fichier : grille identique apres sauvegarder puis charger");
        }

        // Lance tous les tests et affiche le bilan.
        // Renvoie true si tout est bon.
        bool lancerTous() {
            std::cout << "===== Tests unitaires =====" << std::endl;
            testerRegles();
            testerVoisins();
            testerIterations();
            testerCompteurJeu();
            testerFichier();
            std::cout << "===========================" << std::endl;
            std::cout << nbReussis << " reussi(s), " << nbEchoues << " echoue(s)" << std::endl;
            return nbEchoues == 0;
        }
};
