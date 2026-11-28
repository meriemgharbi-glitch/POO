#ifndef CAPTEUR_H_INCLUDED
#define CAPTEUR_H_INCLUDED
#include <string>
using namespace std;

class capteur{
protected:
    string id;
    string localisation;
    double valeur;

public:
    capteur(const string& i, const string& loc, double a = 0.0);

    virtual double read()=0;

    //Getters
    string getid()const{
        return id;
    }
    string getLocalisation()const{
        return localisation;
    }
    double getValeur()const{
        return valeur;
    }
};



#endif // CAPTEUR_H_INCLUDED
