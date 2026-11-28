#ifndef ALERT_H_INCLUDED
#define ALERT_H_INCLUDED
#include "NiveauAlerte.h"
#include <string>
using namespace std;
class alert{
private:
    string sensorId;
    double value;
    NiveauAlerte level;

public:
    alert( string s, double val, NiveauAlerte lev);
    void afficher()const;
    //Getters
    string getSensorId()const;
    double getValue()const;
    NiveauAlerte getLevel()const;
};


#endif // ALERT_H_INCLUDED
