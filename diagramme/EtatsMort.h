#pragma once
#include "EtatCellule.h"

class EtatsMort : public Etats {
public:
    bool estVivant() const override {
        return false;
    }
    char symbole() const override {
        return '0';
    }
    static const EtatsMort& instance() {
        static EtatsMort instanceUnique;
        return instanceUnique;
    }
    EtatsMort(const EtatsMort&) = delete;

protected:
    EtatsMort() {}
};
