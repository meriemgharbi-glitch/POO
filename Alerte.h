#ifndef ALERTE_H_INCLUDED
#define ALERTE_H_INCLUDED
#include <string>
#include "NiveauAlerte.h"
using namespace std;

class Alerte {
private:
    string idCapteur;       // identifiant du capteur qui a déclenché l'alerte
    string emplacement;     // où se trouve le capteur (ex : "Armoire 1")
    double valeur;          // température mesurée
    NiveauAlerte niveau;    // gravité de l'alerte

public:
    // Constructeur par défaut (nécessaire pour créer un tableau d'Alerte)
    Alerte();

    // Constructeur paramétré
    Alerte(string idCapteur, string emplacement, double valeur, NiveauAlerte niveau);

    // Affiche l'alerte sur plusieurs lignes dans la console
    void afficher() const;

    // Retourne l'alerte sur une seule ligne (utile pour l'historique et les fichiers)
    string versChaine() const;

    // Getters
    string getIdCapteur() const;
    string getEmplacement() const;
    double getValeur() const;
    NiveauAlerte getNiveau() const;
};

#endif // ALERTE_H_INCLUDED