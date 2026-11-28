#ifndef CAPTEUR_H_INCLUDED
#define CAPTEUR_H_INCLUDED
#include <string>
using namespace std;

// Classe abstraite : on ne peut pas créer un objet Capteur directement,
// seulement des objets des classes dérivées (CapteurTemperature, ...)
class Capteur {
protected:
    string id;              // identifiant du capteur (ex : "C1")
    string emplacement;     // où se trouve le capteur (ex : "Armoire 1")
    double valeur;          // dernière valeur mesurée

public:
    // Constructeur : la valeur initiale est 0 si on ne la donne pas
    Capteur(string id, string emplacement, double valeur = 0.0);

    // Destructeur virtuel : obligatoire pour pouvoir faire
    // delete sur un Capteur* qui pointe vers un objet dérivé
    virtual ~Capteur();

    // Méthode virtuelle pure : chaque capteur dérivé la définit à sa façon
    virtual double lire() = 0;

    // Modifie la valeur mesurée (utile pour la simulation)
    void setValeur(double valeur);

    // Getters
    string getId() const;
    string getEmplacement() const;
    double getValeur() const;
};

#endif // CAPTEUR_H_INCLUDED