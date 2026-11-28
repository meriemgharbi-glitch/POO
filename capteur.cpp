#include "capteur.h"
#include <iostream>
using namespace std;

capteur::capteur(const string& i, const string& loc, const double& val):id(i), localisation(loc) ,valeur(val){};

virtual double capteur::read()=0;

//Getters
string capteur::getid()const{
    return id;
}
string capteur::getLocalisation()const{
    return localisation;
}
double capteur::getValeur()const{
    return valeur;
}

