#include "Servomoteur.h"

Servomoteur::Servomoteur(int broche)
    : Actionneur("Servomoteur", broche) {
}

void Servomoteur::init() {
    servo.attach(broche);
    desactiver();
}

void Servomoteur::activer() {
    servo.write(angleVerrouille);
}

void Servomoteur::desactiver() {
    servo.write(angleDeverrouille);
}