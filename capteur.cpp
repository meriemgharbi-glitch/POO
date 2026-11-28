#include "Capteur.h"
using namespace std;

// Constructeur : on garde l'identifiant, l'emplacement et la valeur initiale
Capteur::Capteur(string id, string emplacement, double valeur)
    : id(id), emplacement(emplacement), valeur(valeur) {
}

// Destructeur : rien à libérer ici, mais il doit être virtuel (voir le .h)
Capteur::~Capteur() {
}

// Remarque : lire() n'est PAS défini ici, car c'est une méthode virtuelle pure

void Capteur::setValeur(double valeur) {
    this->valeur = valeur;
}

string Capteur::getId() const {
    return id;
}

string Capteur::getEmplacement() const {
    return emplacement;
}

double Capteur::getValeur() const {
    return valeur;
}