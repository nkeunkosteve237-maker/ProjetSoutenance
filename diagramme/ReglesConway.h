#pragma once
#include "Regles.h"
#include "EtatsVivant.h"
#include "EtatsMort.h"

class ReglesConway : public Regles {
public:
    const Etats& etatSuivant(int nbVoisinsVivants, const Etats& actuel) const override {
        if (actuel.estVivant()) {
            if (nbVoisinsVivants == 2 || nbVoisinsVivants == 3) {
                return EtatsVivant::instance();
            } else {
                return EtatsMort::instance();
            }
        } else {
            if (nbVoisinsVivants == 3) {
                return EtatsVivant::instance();
            } else {
                return EtatsMort::instance();
            }
        }
    }
};
