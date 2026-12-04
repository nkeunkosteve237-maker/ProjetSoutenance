#pragma once
#include "EtatCellule.h"

class EtatsVivant : public Etats {
public:
    bool estVivant() const override {
        return true;
    }
    char symbole() const override {
        return '1';
    }
    static const EtatsVivant& instance() {
        static EtatsVivant instanceUnique;
        return instanceUnique;
    }
    EtatsVivant(const EtatsVivant&) = delete;

protected:
    EtatsVivant() {}
};
