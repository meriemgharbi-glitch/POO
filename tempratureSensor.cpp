#include "temperatureSensor.h"
using namespace std;

temperatureSensor::temperatureSensor(string i, string loc, double a, double x) : Capteur(i, loc, a), offset(x) {
}

double temperatureSensor::read(){
    return valeur + offset;
}

void temperatureSensor::calibrate(double newOffset) {
    offset = newOffset;
}
