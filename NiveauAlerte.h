#ifndef NIVEAU_ALERTE_H_INCLUDED
#define NIVEAU_ALERTE_H_INCLUDED
#include <string>
using namespace std;

enum class NiveauAlerte{
    normal,
    avertissement,
    critique
};

string niveauAlerteEnChaine(NiveauAlerte niveau);

#endif // NIVEAU_ALERTE_H_INCLUDED
