#include <iostream>
#include <sstream>
#include "Alerte.h"
using namespace std;

// Constructeur par défaut : alerte vide, niveau normal
Alerte::Alerte() : idCapteur(""), emplacement(""), valeur(0), niveau(NiveauAlerte::normal) {
}

// Constructeur paramétré
Alerte::Alerte(string idCapteur, string emplacement, double valeur, NiveauAlerte niveau)
    : idCapteur(idCapteur), emplacement(emplacement), valeur(valeur), niveau(niveau) {
}

// Affiche toutes les informations de l'alerte, une par ligne
void Alerte::afficher() const {
    cout << "ALERTE :" << endl;
    cout << "Capteur : " << idCapteur << endl;
    cout << "Emplacement : " << emplacement << endl;
    cout << "Temperature : " << valeur << " C" << endl;
    cout << "Niveau : " << niveauAlerteEnChaine(niveau) << endl;
}

string Alerte::getIdCapteur() const {
    return idCapteur;
}

string Alerte::getEmplacement() const {
    return emplacement;
}

double Alerte::getValeur() const {
    return valeur;
}

NiveauAlerte Alerte::getNiveau() const {
    return niveau;
}