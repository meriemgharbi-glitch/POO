#include "CapteurTemperature.h"
using namespace std;

// On envoie id, emplacement et valeur au constructeur de Capteur,
// puis on initialise l'offset
CapteurTemperature::CapteurTemperature(string id, string emplacement, double valeur, double offset)
    : Capteur(id, emplacement, valeur), offset(offset) {
}

// Retourne la température corrigée par l'offset
double CapteurTemperature::lire() {
    return valeur + offset;
}

// Change l'offset d'étalonnage
void CapteurTemperature::calibrer(double nouvelOffset) {
    offset = nouvelOffset;
}