#include <iostream>
#include "MoniteurTemperature.h"
#include "ErreurCapteur.h"
using namespace std;

// Constructeur paramétré : tailleMax = nombre maximal d'éléments par tableau
// (20 par défaut si on ne donne pas de valeur, voir le fichier .h)
MoniteurTemperature::MoniteurTemperature(int tailleMax) {
    if (tailleMax <= 0) {
        tailleMax = 1;
    }
    this->tailleMax = tailleMax;

    capteurs = new Capteur*[tailleMax];
    seuils = new Seuil[tailleMax];
    observateurs = new Observateur*[tailleMax];
    historique = new Alerte[tailleMax];

    nbCapteurs = 0;
    nbSeuils = 0;
    nbObservateurs = 0;
    nbAlertes = 0;
}

// Destructeur : libère toute la mémoire allouée avec new
// 1) delete sur chaque capteur (chacun a été créé avec new dans main)
// 2) delete[] sur chaque tableau (créés avec new[] dans le constructeur)
// Les observateurs ne sont pas supprimés ici : ils appartiennent à main
MoniteurTemperature::~MoniteurTemperature() {
    for (int i = 0; i < nbCapteurs; i++) {
        delete capteurs[i];
    }
    delete[] capteurs;
    delete[] seuils;
    delete[] observateurs;
    delete[] historique;
}

// Compare la valeur à tous les seuils et retourne le niveau
// le plus élevé parmi les seuils dépassés (normal si aucun)
NiveauAlerte MoniteurTemperature::evaluer(double valeur) {
    NiveauAlerte resultat = NiveauAlerte::normal;
    for (int i = 0; i < nbSeuils; i++) {
        if (seuils[i].estDepasse(valeur) && seuils[i].getNiveau() > resultat) {
            resultat = seuils[i].getNiveau();
        }
    }
    return resultat;
}

// Envoie l'alerte à tous les observateurs attachés
void MoniteurTemperature::notifierTous(const Alerte& a) {
    for (int i = 0; i < nbObservateurs; i++) {
        observateurs[i]->notifier(a);
    }
}

// Ajoute un capteur dans le tableau (le moniteur en devient propriétaire)
void MoniteurTemperature::ajouterCapteur(Capteur* c) {
    if (nbCapteurs < tailleMax) {
        capteurs[nbCapteurs] = c;
        nbCapteurs++;
    } else {
        cout << "Tableau de capteurs plein" << endl;
    }
}

// Ajoute un seuil (limite + niveau) dans le tableau des seuils
void MoniteurTemperature::ajouterSeuil(Seuil s) {
    if (nbSeuils < tailleMax) {
        seuils[nbSeuils] = s;
        nbSeuils++;
    } else {
        cout << "Tableau de seuils plein" << endl;
    }
}

// Attache un observateur : il recevra désormais toutes les alertes
void MoniteurTemperature::attacher(Observateur* o) {
    if (nbObservateurs < tailleMax) {
        observateurs[nbObservateurs] = o;
        nbObservateurs++;
    } else {
        cout << "Tableau d'observateurs plein" << endl;
    }
}

// Détache un observateur : il ne recevra plus d'alertes
// (on décale les éléments suivants vers la gauche pour boucher le trou)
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

// Lit chaque capteur, évalue la mesure, puis crée et envoie une alerte
// si un seuil est dépassé. Si un capteur lance une ErreurCapteur,
// on l'attrape et on passe au capteur suivant.
void MoniteurTemperature::verifierTout() {
    for (int i = 0; i < nbCapteurs; i++) {
        try {
            double valeur = capteurs[i]->lire();   // appel polymorphe
            NiveauAlerte niveau = evaluer(valeur);

            if (niveau != NiveauAlerte::normal) {
                Alerte a(capteurs[i]->getId(), capteurs[i]->getEmplacement(), valeur, niveau);
                if (nbAlertes < tailleMax) {
                    historique[nbAlertes] = a;
                    nbAlertes++;
                }
                notifierTous(a);
            } else {
                cout << "[OK] " << capteurs[i]->getEmplacement()
                     << " (" << capteurs[i]->getId() << ") : "
                     << valeur << " C" << endl;
            }
        }
        catch (ErreurCapteur& e) {
            cout << "[ERREUR] Capteur " << capteurs[i]->getId()
                 << " defaillant : " << e.getMessage() << endl;
        }
    }
}

// Affiche dans la console toutes les alertes enregistrées
void MoniteurTemperature::afficherHistorique() {
    if (nbAlertes == 0) {
        cout << "Aucune alerte enregistree." << endl;
        return;
    }
    cout << "=== Historique des alertes ===" << endl;
    for (int i = 0; i < nbAlertes; i++) {
        cout << historique[i].versChaine() << endl;
    }
}
