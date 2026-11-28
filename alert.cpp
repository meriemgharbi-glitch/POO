#include "alert.h"


using namespace std;

alert:: alert( string s, double val, alertLevel lev):sensorId(s),valeur(val),level(lev)){};


void alert::afficher()const{
    cout << "ALERTE:"<< endl;
    cout << "Capteur :"<< sensorId<< endl;
    cout << "Temperature :"<< value <<"C" << endl;
    cout << "Niveau :"<< levelToString(level) << endl;
}

string alert::getSensorId()const{
    return sensorId;
}
double alert::getValue()const{
    return value;
}
alertLevel alert::getLevel()const{
    return level;
}
