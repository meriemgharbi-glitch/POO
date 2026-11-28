
#include <iostream>
#include "MoniteurTemperature.h"

using namespace std;

// Constructeur
MoniteurTemperature::MoniteurTemperature(int tailleMax) {

    if (tailleMax <= 0) {
        tailleMax = 1;
    }

    this->tailleMax = tailleMax;

    capteurs = new Capteur*[tailleMax];
    seuils = new Seuil[tailleMax];
    observateurs = new Observateur*[tailleMax];

    nbCapteurs = 0;
    nbSeuils = 0;
    nbObservateurs = 0;
}

// Destructeur
MoniteurTemperature::~MoniteurTemperature() {

    for (int i = 0; i < nbCapteurs; i++) {
        delete capteurs[i];
    }

    delete[] capteurs;
    delete[] seuils;
    delete[] observateurs;
}

// Retourne l'etat du ventilateur
bool MoniteurTemperature::estVentilateurActif() const {
    return ventilateur.estActif();
}

// Evalue la temperature selon les seuils
NiveauAlerte MoniteurTemperature::evaluer(double valeur) {

    NiveauAlerte resultat = NiveauAlerte::normal;

    for (int i = 0; i < nbSeuils; i++) {

        if (seuils[i].estDepasse(valeur) &&
            seuils[i].getNiveau() > resultat) {

            resultat = seuils[i].getNiveau();
        }
    }

    return resultat;
}

// Notifie tous les observateurs
void MoniteurTemperature::notifierTous(const Alerte& a) {

    for (int i = 0; i < nbObservateurs; i++) {
        observateurs[i]->notifier(a);
    }
}

// Ajoute un capteur
void MoniteurTemperature::ajouterCapteur(Capteur* c) {

    if (nbCapteurs < tailleMax) {
        capteurs[nbCapteurs] = c;
        nbCapteurs++;
    }
    else {
        cout << "Tableau de capteurs plein" << endl;
    }
}

// Ajoute un seuil
void MoniteurTemperature::ajouterSeuil(Seuil s) {

    if (nbSeuils < tailleMax) {
        seuils[nbSeuils] = s;
        nbSeuils++;
    }
    else {
        cout << "Tableau de seuils plein" << endl;
    }
}

// Attache un observateur
void MoniteurTemperature::attacher(Observateur* o) {

    if (nbObservateurs < tailleMax) {
        observateurs[nbObservateurs] = o;
        nbObservateurs++;
    }
    else {
        cout << "Tableau d'observateurs plein" << endl;
    }
}

// Detache un observateur
void MoniteurTemperature::detacher(Observateur* o) {

    for (int i = 0; i < nbObservateurs; i++) {

        if (observateurs[i] == o) {

            for (int j = i; j < nbObservateurs - 1; j++) {
                observateurs[j] = observateurs[j + 1];
            }

            nbObservateurs--;
            return;
        }
    }
}

// Verification de toutes les temperatures
void MoniteurTemperature::verifierTout() {

    // Etat du ventilateur au debut du cycle
    bool ventilateurDejaActif = ventilateur.estActif();

    // Verifier si tous les capteurs sont normaux
    bool tousNormaux = true;

    for (int i = 0; i < nbCapteurs; i++) {

        double valeur = capteurs[i]->lire();

        // Detection d'une mesure impossible
        if (valeur < -273.15) {

            tousNormaux = false;

            cout << "\n[ERREUR] Capteur "
                 << capteurs[i]->getId()
                 << " : temperature impossible : "
                 << valeur << " C" << endl;

            continue;
        }

        NiveauAlerte niveau = evaluer(valeur);

        // CAS 1 : Temperature normale
        if (niveau == NiveauAlerte::normal) {

            cout << "\n[NORMAL] "
                 << capteurs[i]->getEmplacement()
                 << " : " << valeur << " C" << endl;
        }

        // CAS 2 : Avertissement
        else if (niveau == NiveauAlerte::avertissement) {

            tousNormaux = false;

            // Activation du ventilateur
            ventilateur.activer();

            Alerte a(
                capteurs[i]->getId(),
                capteurs[i]->getEmplacement(),
                valeur,
                NiveauAlerte::avertissement
            );

            notifierTous(a);
        }

        // CAS 3 : Temperature critique
        else if (niveau == NiveauAlerte::critique) {

            tousNormaux = false;

            if (ventilateurDejaActif) {

                // La temperature reste dangereuse
                // alors que le ventilateur fonctionnait deja

                Alerte a(
                    capteurs[i]->getId(),
                    capteurs[i]->getEmplacement(),
                    valeur,
                    NiveauAlerte::critique
                );

                notifierTous(a);

                cout << "\n[CRITIQUE] "
                     << "La ventilation est insuffisante !"
                     << endl;
            }
            else {

                // Premier cycle : activation de la ventilation
                ventilateur.activer();

                Alerte a(
                    capteurs[i]->getId(),
                    capteurs[i]->getEmplacement(),
                    valeur,
                    NiveauAlerte::avertissement
                );

                notifierTous(a);
            }
        }
    }

    // Arret automatique lorsque tous les capteurs
    // sont revenus a une temperature normale

    if (tousNormaux) {
        ventilateur.desactiver();
    }

    // Affichage de l'etat du ventilateur
    cout << "\n========================================" << endl;

    cout << "ETAT DU VENTILATEUR : "
         << (ventilateur.estActif()
             ? "EN MARCHE"
             : "ARRETE")
         << endl;

    cout << "========================================" << endl;
}
