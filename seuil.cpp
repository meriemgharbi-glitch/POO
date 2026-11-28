#include "Seuil.h"
using namespace std;

// Constructeur par défaut : seuil à 0 avec le niveau normal
Seuil::Seuil() : limite(0), niveau(NiveauAlerte::normal) {
}

// Constructeur paramétré : on garde la limite et le niveau donnés
Seuil::Seuil(double limite, NiveauAlerte niveau) : limite(limite), niveau(niveau) {
}

// Vrai si la valeur est supérieure ou égale à la limite
bool Seuil::estDepasse(double valeur) const {
    return valeur >= limite;
}

double Seuil::getLimite() const {
    return limite;
}

NiveauAlerte Seuil::getNiveau() const {
    return niveau;
}