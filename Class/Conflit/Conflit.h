#ifndef INC_2CCPP_PROJET_CONFLIT_H
#define INC_2CCPP_PROJET_CONFLIT_H

#pragma once

class Evenement;
class Programme;

class Conflit {
public:
    static bool chevauche(const Evenement& evenement1, const Evenement& evenement2);
    static bool verifierConflit(Programme& programme, const Evenement& evenement);
};


#endif //INC_2CCPP_PROJET_CONFLIT_H
