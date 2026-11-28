#ifndef SEUIL_H_INCLUDED
#define SEUIL_H_INCLUDED
#include "NiveauAlerte.h"
using namespace std;

class Seuil {
private:
    double limite;          // température à partir de laquelle le seuil est atteint
    NiveauAlerte niveau;    // niveau d'alerte associé à ce seuil

public:
    // Constructeur par défaut (nécessaire pour créer un tableau de Seuil)
    Seuil();

    // Constructeur paramétré
    Seuil(double limite, NiveauAlerte niveau);

    // Retourne vrai si la valeur atteint ou dépasse la limite
    bool estDepasse(double valeur) const;

    // Getters
    double getLimite() const;
    NiveauAlerte getNiveau() const;
};

#endif // SEUIL_H_INCLUDED