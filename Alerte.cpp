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

// Construit une ligne de texte, par exemple :
// [critique] Armoire 1 (C1) : 65 C
string Alerte::versChaine() const {
    ostringstream flux;
    flux << "[" << niveauAlerteEnChaine(niveau) << "] " << emplacement
         << " (" << idCapteur << ") : " << valeur << " C";
    return flux.str();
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