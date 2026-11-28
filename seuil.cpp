#include "seuil.h"

seuil::seuil( double l, NiveauAlerte x):limit(l), level(x){};

bool seuil::isExceeded( double t)const{
    return t>= limite;
}

 //Getters
double seuil::getLimit()const{
    return limit;
}
NiveauAlerte seuil::getLevel()const{
    return level;
}
