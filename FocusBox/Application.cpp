#include "Application.h"

Application::Application()
    : bouton("Bouton", D5),
      potentiometre("Potentiometre", A0),
      ultrason("Ultrason", D7),
      led(D3),
      buzzer(D6),
      servo(D8),
      sessionEnCours(false),
      debutSession(0),
      dureeSession(0),
      dernieresMinutes(-1)
{
}

Application::~Application() {
}

Application& Application::operator+=(int minutes) {
    historiqueSessions.push_back(minutes);
    return *this;
}

void Application::init() {
    Serial.begin(115200);
    Serial.println("Demarrage de la FocusBox...");

    bouton.init();
    potentiometre.init();
    ultrason.init();
    led.init();
    buzzer.init();
    servo.init();
    lcd.init();

    servo.desactiver();
    lcd.afficherMessage("FocusBox prete");

    try {
        if (ultrason.lireValeur() < 0) {
            throw "Erreur : aucun echo ultrason recu !";
        }

        Serial.println("Capteur ultrason : mesure valide.");
    }
    catch (const char* msg) {
        Serial.println(msg);
        lcd.afficherMessage("Verifier capteur");
    }
}

void Application::run() {
    if (!sessionEnCours) {
        int minutes = 15 + (potentiometre.lireValeur() * 75) / 1023;

        if (minutes != dernieresMinutes) {
            lcd.afficherMessage("Duree: " + String(minutes) + " min");
            dernieresMinutes = minutes;
        }

        if (bouton.lireValeur() == 1) {
            dureeSession = minutes * 60000UL;
            debutSession = millis();

            servo.activer();
            led.activer();
            lcd.afficherMessage("Au travail !");
            Serial.println("Session demarree");

            sessionEnCours = true;
            dernieresMinutes = -1;
        }
    }
    else {
        unsigned long ecoule = millis() - debutSession;
        unsigned long restantSec = 0;
        if (dureeSession > ecoule) {
            restantSec = (dureeSession - ecoule) / 1000;
        }
        String texteTemps = "Reste: " + String(restantSec / 60) + "m " + String(restantSec % 60) + "s";
        bool afficherTemps = ((ecoule / 1000) % 2 == 1);

        float distance = ultrason.lireValeur();

        if (distance < 0) {
            buzzer.activer();
            if (afficherTemps) {
                lcd.afficherMessage(texteTemps);
            } else {
                lcd.afficherMessage("Pas de mesure");
            }
        }
        else if (distance > 80) {
            buzzer.activer();
            if (afficherTemps) {
                lcd.afficherMessage(texteTemps);
            } else {
                lcd.afficherMessage("Reviens au PC !");
            }
        }
        else {
            buzzer.desactiver();
            if (afficherTemps) {
                lcd.afficherMessage(texteTemps);
            } else {
                lcd.afficherMessage("Au travail !");
            }
        }

        if (ecoule >= dureeSession) {
            servo.desactiver();
            led.desactiver();
            buzzer.desactiver();
            lcd.afficherMessage("Session finie !");
            Serial.println("Session terminee !");

            *this += (dureeSession / 60000);

            sessionEnCours = false;
            delay(2000);
        }
    }

    delay(200);
}