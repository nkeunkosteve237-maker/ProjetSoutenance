#pragma once
#include "EtatCellule.h"

class Cellule {
private:
    const Etats* etat;

public:
    Cellule(const Etats& e) : etat(&e) {}

    bool estVivant() const {
        return etat->estVivant();
    }
    bool estObstacle() const {
        return etat->estObstacle();
    }
    const Etats& getEtat() const {
        return *etat;
    }
    void setEtat(const Etats& e) {
        etat = &e;
    }
};
