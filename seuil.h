#ifndef SEUIL_H_INCLUDED
#define SEUIL_H_INCLUDED
#include "alertLevel.h"
#include <iostream>
using namespace std;

class seuil{
private:
    double limit;
    alertLevel level;

public:
    seuil( double l, alertLevel x);
    bool isExceeded( double t)const;
    //Getters
    double getLimit()const{
        return limit;
    }
    alertLevel getLevel()const{
        return level;
    }
};


#endif // SEUIL_H_INCLUDED
