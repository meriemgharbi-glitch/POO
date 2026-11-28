#ifndef SEUIL_H_INCLUDED
#define SEUIL_H_INCLUDED
#include "NiveauAlerte.h"
#include <iostream>
using namespace std;

class seuil{
private:
    double limit;
    NiveauAlerte level;

public:
    seuil( double l, NiveauAlerte x);
    bool isExceeded( double t)const;
    //Getters
    double getLimit()const{
        return limit;
    }
    NiveauAlerte getLevel()const{
        return level;
    }
};


#endif // SEUIL_H_INCLUDED
