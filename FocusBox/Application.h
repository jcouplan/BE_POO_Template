#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <Arduino.h>
#include <vector>

// Capteurs
#include "CapteurTouch.h"
#include "CapteurUltrason.h"
#include "CapteurPotentiometre.h"
#include "CapteurBouton.h"

// Actionneurs
#include "Led.h"
#include "Buzzer.h"
#include "Servomoteur.h"
#include "EcranLCD.h"

class Application {
private:
    CapteurBouton bouton;
    CapteurPotentiometre potentiometre;
    CapteurTouch touch;
    CapteurUltrason ultrason;

    Led led;
    Buzzer buzzer;
    Servomoteur servo;
    EcranLCD lcd;

    bool sessionEnCours;
    unsigned long debutSession;
    unsigned long dureeSession;
    int dernieresMinutes;

    std::vector<int> historiqueSessions;

public:
    Application();
    ~Application();

    void init();
    void run();

    Application& operator+=(int minutes);
};

#endif