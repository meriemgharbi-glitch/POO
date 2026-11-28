#ifndef ALERT_H_INCLUDED
#define ALERT_H_INCLUDED
using namespace std;
class alert{
private:
    string sensorId;
    double value;
    alertLevel level;

public:
    alert( string s, double val, alertLevel lev);
    void afficher()const;
    //Getters
    string getSensorId()const;
    double getValue()const;
    alertLevel getLevel()const;
};


#endif // ALERT_H_INCLUDED
