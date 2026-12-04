#pragma once

class Etats {
public:
    virtual bool estVivant() const = 0;
    virtual bool estObstacle() const {
        return false;
    }
    virtual char symbole() const = 0;
    virtual ~Etats() {}
};
