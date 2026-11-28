#include "NiveauAlerte.h"
using namespace std;

string niveauAlerteEnChaine(NiveauAlerte niveau) {
    switch (niveau) {
        case NiveauAlerte::normal: return "normal";
        case NiveauAlerte::avertissement: return "avertissement";
        case NiveauAlerte::critique: return "critique";
    }
    return "inconnu";
}
