#include <iostream>
using namespace std;
#include <string>

class capteur{
protected:
    string id;
    string localisation;
    double valeur;
public:
    capteur(const string& i, const string& loc, double a = 0.0): id(i), localisation(loc), valeur(a) {};
    string getid()const{
        return id;
    }
    string getLocalisation()const{
        return localisation;
    }
    double getValeur()const{
        return valeur;
    }
    virtual double read()=0;
};
