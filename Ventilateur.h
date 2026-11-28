
#ifndef VENTILATEUR_H
#define VENTILATEUR_H

class Ventilateur {

private:
    bool actif;

public:
    Ventilateur();

    void activer();
    void desactiver();

    bool estActif() const;
};

#endif
