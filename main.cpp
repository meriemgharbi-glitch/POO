
#include <iostream>
#include <limits>
#include <iomanip>

#include "CapteurTemperature.h"
#include "MoniteurTemperature.h"

using namespace std;

// ==========================================
// OBSERVATEUR CONSOLE
// ==========================================

class ObservateurConsole : public Observateur {

public:

    void notifier(const Alerte& alerte) override {

        cout << "\n";
        cout << "============================================\n";

        if (alerte.getNiveau() == NiveauAlerte::avertissement) {
            cout << "          AVERTISSEMENT THERMIQUE\n";
        }
        else if (alerte.getNiveau() == NiveauAlerte::critique) {
            cout << "             ALERTE CRITIQUE\n";
        }

        cout << "============================================\n";

        alerte.afficher();

        cout << "============================================\n";
    }
};


// ==========================================
// FONCTIONS D'INTERFACE
// ==========================================

// Afficher le menu principal
void afficherMenu() {

    cout << "\n\n";

    cout << "================================================\n";
    cout << "          SYSTEME DE SURVEILLANCE THERMIQUE\n";
    cout << "               ARMOIRE ELECTRIQUE\n";
    cout << "================================================\n";

    cout << "\n";
    cout << "  1. Afficher le tableau de bord\n";
    cout << "  2. Modifier la temperature d'un capteur\n";
    cout << "  3. Lancer un cycle de surveillance\n";
    cout << "  4. Afficher l'etat du ventilateur\n";
    cout << "  0. Quitter le programme\n";

    cout << "\n";
    cout << "------------------------------------------------\n";
    cout << "Votre choix : ";
}


// Lire un entier correctement
int lireChoix() {

    int choix;

    while (!(cin >> choix)) {

        cout << "Entree invalide. Reessayez : ";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    return choix;
}


// Lire une temperature correctement
double lireTemperature() {

    double temperature;

    while (!(cin >> temperature)) {

        cout << "Valeur invalide. Reessayez : ";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    return temperature;
}


// ==========================================
// TABLEAU DE BORD
// ==========================================

void afficherTableauDeBord(
    CapteurTemperature* capteurs[],
    int nombre,
    MoniteurTemperature& moniteur
) {

    cout << "\n";
    cout << "================================================\n";
    cout << "              TABLEAU DE BORD\n";
    cout << "================================================\n";

    cout << left
         << setw(12) << "CAPTEUR"
         << setw(20) << "EMPLACEMENT"
         << setw(15) << "TEMP."
         << "ETAT\n";

    cout << "------------------------------------------------\n";

    for (int i = 0; i < nombre; i++) {

        double temperature = capteurs[i]->lire();

        cout << left
             << setw(12) << capteurs[i]->getId()
             << setw(20) << capteurs[i]->getEmplacement();

        cout << fixed << setprecision(1)
             << setw(15) << temperature;

        if (temperature < -273.15) {

            cout << "ERREUR CAPTEUR";

        }
        else if (temperature < 30.0) {

            cout << "NORMAL";

        }
        else if (temperature < 45.0) {

            cout << "AVERTISSEMENT";

        }
        else {

            cout << "CRITIQUE";

        }

        cout << endl;
    }

    cout << "------------------------------------------------\n";

    cout << "VENTILATEUR : ";

    if (moniteur.estVentilateurActif()) {
        cout << "EN MARCHE\n";
    }
    else {
        cout << "ARRETE\n";
    }

    cout << "SEUIL AVERTISSEMENT : 30 C\n";
    cout << "SEUIL CRITIQUE      : 45 C\n";

    cout << "================================================\n";
}


// ==========================================
// MODIFICATION DE TEMPERATURE
// ==========================================

void modifierTemperature(
    CapteurTemperature* capteurs[],
    int nombre
) {

    cout << "\n";
    cout << "========== MODIFICATION TEMPERATURE ==========\n";

    for (int i = 0; i < nombre; i++) {

        cout << i + 1 << ". "
             << capteurs[i]->getId()
             << " - "
             << capteurs[i]->getEmplacement()
             << " : "
             << capteurs[i]->lire()
             << " C\n";
    }

    cout << "\nSelectionnez un capteur : ";

    int numero = lireChoix();

    if (numero < 1 || numero > nombre) {

        cout << "\nNumero de capteur invalide.\n";

        return;
    }

    cout << "\nNouvelle temperature : ";

    double temperature = lireTemperature();

    capteurs[numero - 1]->setValeur(temperature);

    cout << "\nTemperature mise a jour avec succes !\n";

    cout << "Nouveau relevé : "
         << capteurs[numero - 1]->lire()
         << " C\n";

    cout << "\nRemarque : lancez un cycle de surveillance "
         << "pour evaluer cette mesure.\n";
}


// ==========================================
// ETAT DU VENTILATEUR
// ==========================================

void afficherEtatVentilateur(MoniteurTemperature& moniteur) {

    cout << "\n";
    cout << "========== ETAT DU VENTILATEUR ==========\n";

    if (moniteur.estVentilateurActif()) {

        cout << "Etat : EN MARCHE\n";

        cout << "Action : Refroidissement de l'armoire\n";
    }
    else {

        cout << "Etat : ARRETE\n";

        cout << "Action : Aucune ventilation necessaire\n";
    }

    cout << "=========================================\n";
}


// ==========================================
// PROGRAMME PRINCIPAL
// ==========================================

int main() {

    // 1. INITIALISATION DU SYSTEME

    ObservateurConsole observateur;

    MoniteurTemperature moniteur;

    moniteur.attacher(&observateur);


    // 2. CONFIGURATION DES SEUILS

    moniteur.ajouterSeuil(
        Seuil(30.0, NiveauAlerte::avertissement)
    );

    moniteur.ajouterSeuil(
        Seuil(45.0, NiveauAlerte::critique)
    );


    // 3. CREATION DES CAPTEURS

    const int NB_CAPTEURS = 3;

    CapteurTemperature* capteurs[NB_CAPTEURS];

    capteurs[0] = new CapteurTemperature(
        "C1", "Armoire principale", 24.0
    );

    capteurs[1] = new CapteurTemperature(
        "C2", "Armoire secondaire", 26.0
    );

    capteurs[2] = new CapteurTemperature(
        "C3", "Zone moteur", 28.0
    );


    // Ajouter les capteurs au moniteur

    for (int i = 0; i < NB_CAPTEURS; i++) {

        moniteur.ajouterCapteur(capteurs[i]);
    }


    // 4. MESSAGE DE DEMARRAGE

    cout << "\n";
    cout << "================================================\n";
    cout << "       SYSTEME DE SURVEILLANCE THERMIQUE\n";
    cout << "================================================\n";

    cout << "\nInitialisation du systeme...\n";

    cout << "Capteurs connectes : " << NB_CAPTEURS << endl;

    cout << "Seuil avertissement : 30 C\n";

    cout << "Seuil critique : 45 C\n";

    cout << "Ventilateur : ARRETE\n";

    cout << "\nSysteme initialise avec succes !\n";


    // 5. BOUCLE PRINCIPALE

    int choix;

    do {

        afficherMenu();

        choix = lireChoix();

        switch (choix) {

            // Afficher le tableau de bord

            case 1:

                afficherTableauDeBord(
                    capteurs,
                    NB_CAPTEURS,
                    moniteur
                );

                break;


            // Modifier une temperature

            case 2:

                modifierTemperature(
                    capteurs,
                    NB_CAPTEURS
                );

                break;


            // Lancer la surveillance

            case 3:

                cout << "\n";
                cout << "============================================\n";
                cout << "       CYCLE DE SURVEILLANCE THERMIQUE\n";
                cout << "============================================\n";

                moniteur.verifierTout();

                break;


            // Etat du ventilateur

            case 4:

                afficherEtatVentilateur(moniteur);

                break;


            // Quitter

            case 0:

                cout << "\n";
                cout << "Arret du systeme de surveillance...\n";

                cout << "Fermeture du programme.\n";

                break;


            // Choix invalide

            default:

                cout << "\nChoix invalide. Veuillez reessayer.\n";

                break;
        }

    } while (choix != 0);


    return 0;
}
