
#ifndef MONITEURTEMPERATURE_H
#define MONITEURTEMPERATURE_H

#include "Capteur.h"
#include "Seuil.h"
#include "Alerte.h"
#include "Observateur.h"
#include "NiveauAlerte.h"
#include "Ventilateur.h"

class MoniteurTemperature {

private:
    int tailleMax;

    Capteur** capteurs;
    int nbCapteurs;

    Seuil* seuils;
    int nbSeuils;

    Observateur** observateurs;
    int nbObservateurs;

    // Objet ventilateur
    Ventilateur ventilateur;

    // Evaluation de la temperature
    NiveauAlerte evaluer(double valeur);

    // Notification des observateurs
    void notifierTous(const Alerte& a);

public:

    // Constructeur et destructeur
    MoniteurTemperature(int tailleMax = 20);
    ~MoniteurTemperature();

    // Gestion des capteurs
    void ajouterCapteur(Capteur* c);

    // Gestion des seuils
    void ajouterSeuil(Seuil s);

    // Gestion des observateurs
    void attacher(Observateur* o);
    void detacher(Observateur* o);

    // Etat du ventilateur
    bool estVentilateurActif() const;

    // Surveillance thermique
    void verifierTout();
};

#endif
