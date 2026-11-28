#include "alertLevel.h"
using namespace std;

string levelToString( alertLevel level){
    switch(level){
        case alertLevel::normal: return "normal";
        case alertLevel::warning: return "warninig";
        case alertLevel::critical: return "critical";
    }
    return "inconnu";
}
