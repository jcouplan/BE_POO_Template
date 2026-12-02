#ifndef ECRANLCD_H
#define ECRANLCD_H

#include "Actionneur.h"
#include <rgb_lcd.h>

class EcranLCD : public Actionneur {
private:
    rgb_lcd lcd;

public:
    EcranLCD();

    void init();
    void activer();
    void desactiver();
    void afficherMessage(const String& message);
};

#endif