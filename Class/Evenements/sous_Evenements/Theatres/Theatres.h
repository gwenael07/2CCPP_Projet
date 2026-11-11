//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_THEATRES_H
#define INC_2CCPP_PROJET_THEATRES_H


#pragma once

#include "../../Evenement.h"
#include <string>

class Theatres : public Evenement {
private:
    int entracte;
    std::string genre;

public:
    Theatres(std::string nom, std::string date, std::string horaire,
             int duree, double prix, int place_disponible,
             int place_reservees, std::shared_ptr<Salles> salle,
             int entracte, std::string genre);

    void afficher() const override;
    std::string serialiser() const override;
    std::string getType() const override;

    int getEntracte() const;
    std::string getGenre() const;
};



#endif //INC_2CCPP_PROJET_THEATRES_H
