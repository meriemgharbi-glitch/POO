#ifndef CapteurTemperature_H_INCLUDED
#define CapteurTemperature_H_INCLUDED
#include "capteur.h"
#include <string>
using namespace std;

class CapteurTemperature: public capteur{
private:
    double offset;
public:
    CapteurTemperature(string i,string loc, double a = 0.0, double x=0.0);
    double read() override;
    void calibrate(double newoffset);
};
#endif // CapteurTemperature_H_INCLUDED
