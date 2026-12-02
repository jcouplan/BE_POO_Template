# FocusBox

## L'idée du projet

Quand on révise ou qu'on travaille sur ordinateur, le téléphone est la première source de distraction. L'idée est simple, au lieu de compter uniquement sur sa volonté, on enferme son téléphone dans une boîte verrouillée pendant une durée choisie.

La **FocusBox** tourne sur une carte **ESP8266** avec un shield Grove. Elle verrouille physiquement la boîte grâce à un servomoteur et vérifie que l'utilisateur reste bien devant son ordinateur pendant toute la session.

---

## Matériel et branchements

La carte fonctionne en **3,3 V**. Chaque module se branche sur le port correspondant du shield Grove :

- **Potentiomètre** (`A0`) : régler la durée de la session (15 à 90 min)
- **Bouton poussoir** (`D5`) : fermer la boîte et lancer le chrono
- **Capteur à ultrasons** (`D7`) : vérifier la présence devant le PC
- **Servomoteur** (`D6`) : verrouiller / déverrouiller le couvercle
- **Buzzer** (`D8`) : sonner si l'utilisateur quitte son poste
- **LED** (`D9` / port `UART0`) : indiquer qu'une session est en cours
- **Écran LCD RGB** (`I2C` / `D1`-`D2`) : afficher la durée, le temps restant, l'état et les alertes

---

## Comment compiler et téléverser

1. **Installer les cartes et bibliothèques dans l'IDE Arduino :**
   - Installer le support des cartes **ESP8266** via le gestionnaire de cartes (`http://arduino.esp8266.com/stable/package_esp8266com_index.json`).
   - Installer la bibliothèque de l'écran LCD : **Grove - LCD RGB Backlight** (via *Outils > Gérer les bibliothèques...* ou *Croquis > Inclure une bibliothèque > Gérer les bibliothèques*). La bibliothèque `Servo` est déjà incluse par défaut.
2. **Configurer la carte :**
   - Dans **Outils > Type de carte**, sélectionner **NodeMCU 1.0 (ESP-12E Module)**.
   - Dans **Outils > C++ Exceptions**, sélectionner **Enabled** (obligatoire pour la gestion d'erreurs `try / catch` au démarrage).
   - Régler **Upload Speed** sur **921600** et choisir le port **COM** de la carte.
3. **Compiler et envoyer :**
   - Ouvrir le fichier `FocusBox/FocusBox.ino` (l'IDE charge automatiquement tous les fichiers `.h` et `.cpp` du dossier).
   - Cliquer sur **Vérifier** (`✓`) puis **Téléverser** (`→`).

---

## Comment utiliser la FocusBox

1. **Démarrage :** À l'allumage, le servomoteur est en position ouverte et l'écran LCD affiche `FocusBox prete`, suivi de la durée réglée.
2. **Réglage du temps :** Tourner le potentiomètre pour choisir une durée entre **15 et 90 minutes** (mise à jour en direct sur l'écran).
3. **Lancement de la session :** Poser le téléphone dans la boîte, fermer le couvercle et appuyer sur le **bouton poussoir**. Le servomoteur verrouille la boîte, la LED s'allume et l'écran affiche `Au travail !`.
4. **Pendant la session :** L'écran alterne toutes les secondes entre l'état (`Au travail !` / `Reviens au PC !`) et le temps restant (`Reste: XXm XXs`). Le capteur à ultrasons mesure en continu la distance devant le PC : si l'utilisateur s'éloigne à plus de **80 cm**, le buzzer sonne jusqu'à son retour.
5. **Fin du chrono :** Une fois le temps écoulé, le servomoteur déverrouille la boîte, la LED s'éteint, l'écran affiche `Session finie !` et la durée est ajoutée à l'historique.

---

## Architecture du code (C++)

Le projet est découpé en classes modulaires dans le dossier `FocusBox/` :
- **`Composant`** : classe mère abstraite (`nom`, `broche`, méthode virtuelle pure `init()`).
- **`Capteur` et `Actionneur`** : classes abstraites filles définissant respectivement `lireValeur()` et `activer()` / `desactiver()`.
- **Composants concrets** : `CapteurBouton`, `CapteurPotentiometre`, `CapteurUltrason`, `Led`, `Buzzer`, `Servomoteur` et `EcranLCD`.
- **`Application`** : gère les états de la boîte, l'historique des sessions via la STL (`std::vector<int>`), la vérification capteur au démarrage par exception (`try / throw / catch`) et l'ajout d'une session via la surcharge `operator+=`.