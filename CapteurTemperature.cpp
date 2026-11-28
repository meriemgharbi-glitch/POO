#include "CapteurTemperature.h"
using namespace std;

CapteurTemperature::CapteurTemperature(string i, string loc, double a, double x) : Capteur(i, loc, a), offset(x) {
}

double CapteurTemperature::read(){
    return valeur + offset;
}

void CapteurTemperature::calibrate(double newOffset) {
    offset = newOffset;
}
