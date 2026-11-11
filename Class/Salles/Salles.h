//
// Created by gwen on 09/11/2026.
//

#ifndef INC_2CCPP_PROJET_SALLES_H
#define INC_2CCPP_PROJET_SALLES_H
#pragma once
#include <string>

class Salles {
private:
    std::string nom;
    int capacite;
public:
    Salles(std::string nom_, int capacite);
    std::string getNom();
    int getCapacite();
    void setCapacite(int new_capacite);
    void setNom(std::string new_nom);
    void afficher();


};


#endif //INC_2CCPP_PROJET_SALLES_H
