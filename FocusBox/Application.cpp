#include "Application.h"

Application::Application()
    : bouton("Bouton", D5),
      potentiometre("Potentiometre", A0),
      touch("Touch", D6),
      ultrason("Ultrason", D7),

      led(D3),
      buzzer(D4),
      servo(D8),
      
      
      sessionEnCours(false),
      debutSession(0),
      dureeSession(0)
{
}

Application::~Application() {
}

void Application::init() {
    Serial.begin(115200);
    Serial.println("Demarrage de la FocusBox...");

    bouton.init();
    potentiometre.init();
    touch.init();
    ultrason.init();
    led.init();
    buzzer.init();
    servo.init();
    lcd.init();
    lcd.afficherMessage("FocusBox prete");

    try {
        float distanceTest = ultrason.lireValeur();
        if (distanceTest < 0) {
            throw "Erreur : capteur ultrason debranche !";
        }
        Serial.println("Tous les capteurs sont prets.");
    }
    catch (const char* msg) {
        Serial.println(msg);
    }
}

void Application::run() {
    // 5. Mode attente (!sessionEnCours) :
    potentiometre.lireValeur()
    if (bouton.lireValeur() == 1){
        dureeSession = minutes * 60000UL;
        debutSession = millis();

        servo.activer();
        led.activer();
        sessionEnCours = true;
        Serial.println("session en cours")
    } else {
        float distance = ultrason.lireValeur();
    }
    //    - Si bouton appuye : lancer la session (verrouiller servo, allumer led, noter millis())

    // 6. Mode travail (sessionEnCours) :
    //    - Verifier la distance ultrason (si trop loin -> activer buzzer, sinon desactiver)
    //    - Si temps ecoule (millis() - debutSession >= dureeSession) :
    //      deverrouiller servo, eteindre led, enregistrer dans historiqueSessions, repasser a false
}