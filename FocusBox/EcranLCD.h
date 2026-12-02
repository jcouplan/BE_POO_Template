#ifndef ECRANLCD_H
#define ECRANLCD_H

#include "Actionneur.h"
#include <rgb_lcd.h>

class EcranLCD : public Actionneur {
private:
    rgb_lcd lcd;
    String dernierMessage;
public:
    EcranLCD();

    void init();
    void activer();
    void desactiver();
    void afficherMessage(const String& message);
    void afficherMessage(const String& ligne1, const String& ligne2);
};

#endif