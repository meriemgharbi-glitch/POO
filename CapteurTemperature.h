#ifndef CAPTEURTEMPERATURE_H_INCLUDED
#define CAPTEURTEMPERATURE_H_INCLUDED
#include <string>
#include "Capteur.h"
using namespace std;

class CapteurTemperature : public Capteur {
private:
    double offset;      // correction d'étalonnage ajoutée à la mesure

public:
    // Constructeur : valeur et offset valent 0 si on ne les donne pas
    CapteurTemperature(string id, string emplacement, double valeur = 0.0, double offset = 0.0);

    // Retourne la température corrigée (valeur + offset)
    double lire() override;

    // Change l'offset d'étalonnage
    void calibrer(double nouvelOffset);
};

#endif // CAPTEURTEMPERATURE_H_INCLUDED