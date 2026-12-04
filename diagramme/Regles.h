#pragma once
#include "EtatCellule.h"

class Regles {
public:
    virtual const Etats& etatSuivant(int nbVoisinsVivants, const Etats& actuel) const = 0;
    virtual ~Regles() {}
};
