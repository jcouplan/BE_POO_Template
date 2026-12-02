#include "EcranLCD.h"

EcranLCD::EcranLCD()
    : Actionneur("Ecran LCD", -1) {
}

void EcranLCD::init() {
    lcd.begin(16, 2);
    activer();
}

void EcranLCD::activer() {
    lcd.display();
    lcd.setRGB(255, 255, 255);
}

void EcranLCD::desactiver() {
    lcd.noDisplay();
    lcd.setRGB(0, 0, 0);
}

void EcranLCD::afficherMessage(const String& message) {
    if (message == dernierMessage) {
        return;
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(message);

    dernierMessage = message;
}