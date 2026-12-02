#ifndef SERVOMOTEUR_H
#define SERVOMOTEUR_H

#include "Actionneur.h"
#include <Servo.h>

class Servomoteur : public Actionneur {
private:
    Servo servo;
    const int angleVerrouille = 120;
    const int angleDeverrouille = 0;

public:
    Servomoteur(int broche);

    void init();
    void activer();
    void desactiver();
};

#endif