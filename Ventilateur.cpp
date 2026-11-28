
#include <iostream>
#include "Ventilateur.h"

using namespace std;

// Constructeur : ventilateur eteint au depart
Ventilateur::Ventilateur() : actif(false) {
}

// Activer le ventilateur
void Ventilateur::activer() {

    if (!actif) {
        actif = true;
        cout << "\n[VENTILATION] Ventilateur active.\n";
    }
}

// Desactiver le ventilateur
void Ventilateur::desactiver() {

    if (actif) {
        actif = false;
        cout << "\n[VENTILATION] Ventilateur arrete.\n";
    }
}

// Verifier l'etat du ventilateur
bool Ventilateur::estActif() const {
    return actif;
}
