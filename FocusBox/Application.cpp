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

    try {
        float distanceTest = ultrason.lireValeur();
        if (distanceTest < 0) {
            // Si la distance est negative, on declenche une erreur
            throw std::runtime_error("Erreur : capteur ultrason debranche !");
        }
        Serial.println("Tous les capteurs sont prets.");
    }
    catch (const std::exception& e) {
        // On recupere le message d'erreur sans faire planter la carte
        Serial.println(e.what());
    }
}

void Application::run() {
    // 5. Mode attente (!sessionEnCours) :
    //    - Lire le potentiometre et convertir en duree (en ms)
    //    - Si bouton appuye : lancer la session (verrouiller servo, allumer led, noter millis())

    // 6. Mode travail (sessionEnCours) :
    //    - Verifier la distance ultrason (si trop loin -> activer buzzer, sinon desactiver)
    //    - Si temps ecoule (millis() - debutSession >= dureeSession) :
    //      deverrouiller servo, eteindre led, enregistrer dans historiqueSessions, repasser a false
}