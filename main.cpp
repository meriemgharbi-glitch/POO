#include "CapteurTemperature.h"
#include "MoniteurTemperature.h"

class ObservateurConsole : public Observateur {
public:
    void notifier(const Alerte& alerte) override {
        alerte.afficher();
    }
};

int main() {
    ObservateurConsole observateur;
    MoniteurTemperature moniteur;

    moniteur.attacher(&observateur);

    moniteur.ajouterSeuil(Seuil(30.0, NiveauAlerte::avertissement));
    moniteur.ajouterSeuil(Seuil(45.0, NiveauAlerte::critique));

    moniteur.ajouterCapteur(new CapteurTemperature("C1", "Bureau", 24.0));
    moniteur.ajouterCapteur(new CapteurTemperature("C2", "Armoire 1", 52.0));
    moniteur.ajouterCapteur(new CapteurTemperature("C3", "Capteur en erreur", -300.0));

    moniteur.verifierTout();
    return 0;
}
