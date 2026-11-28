#ifndef MONITEURTEMPERATURE_H
#define MONITEURTEMPERATURE_H

#include "Capteur.h"
#include "Seuil.h"
#include "Alerte.h"
#include "Observateur.h"
#include "NiveauAlerte.h"

class MoniteurTemperature {
private:
    int tailleMax;               // capacité maximale de chaque tableau

    Capteur** capteurs;          // tableau de pointeurs vers les capteurs
    int nbCapteurs;

    Seuil* seuils;               // tableau de seuils
    int nbSeuils;

    Observateur** observateurs;  // tableau de pointeurs vers les observateurs
    int nbObservateurs;

    Alerte* historique;          // tableau des alertes déjà créées
    int nbAlertes;

    // Retourne le niveau le plus élevé parmi les seuils dépassés
    NiveauAlerte evaluer(double valeur);

    // Envoie l'alerte à tous les observateurs attachés
    void notifierTous(const Alerte& a);

public:
    // Constructeur paramétré (tailleMax = 20 par défaut)
    MoniteurTemperature(int tailleMax = 20);

    // Destructeur : libère la mémoire
    ~MoniteurTemperature();

    void ajouterCapteur(Capteur* c);
    void ajouterSeuil(Seuil s);
    void attacher(Observateur* o);
    void detacher(Observateur* o);
    void verifierTout();
    void afficherHistorique();
};

#endif
