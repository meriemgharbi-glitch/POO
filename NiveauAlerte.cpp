#include "NiveauAlerte.h"
using namespace std;

string levelToString( NiveauAlerte level){
    switch(level){
        case NiveauAlerte::normal: return "normal";
        case NiveauAlerte::avertissement: return "warninig";
        case NiveauAlerte::critique: return "critical";
    }
    return "inconnu";
}
