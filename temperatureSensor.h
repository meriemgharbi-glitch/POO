#ifndef TEMPERATURESENSOR_H_INCLUDED
#define TEMPERATURESENSOR_H_INCLUDED
#include "capteur.h"
#include <string>
using namespace std;

class temperatureSensor: public capteur{
private:
    double offset;
public:
    temperatureSensor(string i,string loc, double a = 0.0, double x=0.0);
    double read() override;
    void calibrate(double newoffset);
};
#endif // TEMPERATURESENSOR_H_INCLUDED
