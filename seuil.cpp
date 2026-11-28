#include "seuil.h"

seuil::seuil( double l, alertLevel x):limit(l), alertLevel(x){};

bool seuil::isExceeded( double t)const{
    return t>= limite;
}

 //Getters
double seuil::getLimit()const{
    return limit;
}
alertLevel seuil::getLevel()const{
    return level;
}
