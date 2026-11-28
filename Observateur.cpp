#include "Observateur.h"
using namespace std;

// Destructeur : rien à libérer, mais il doit être virtuel (voir le .h)
Observateur::~Observateur() {
}

// Remarque : notifier() n'est PAS défini ici, car c'est une méthode virtuelle pure