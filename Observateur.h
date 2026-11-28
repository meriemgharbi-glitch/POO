#ifndef OBSERVATEUR_H_INCLUDED
#define OBSERVATEUR_H_INCLUDED
#include "Alerte.h"
using namespace std;

// Interface : classe abstraite qui contient seulement une méthode virtuelle pure.
// Chaque observateur (console, fichier, LED, ...) décide quoi faire d'une alerte.
class Observateur {
public:
    // Destructeur virtuel : obligatoire pour pouvoir supprimer
    // un objet dérivé à partir d'un Observateur*
    virtual ~Observateur();

    // Appelée par le moniteur à chaque alerte
    virtual void notifier(const Alerte& a) = 0;
};

#endif // OBSERVATEUR_H_INCLUDED