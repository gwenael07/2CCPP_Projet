//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_CONCERTS_H
#define INC_2CCPP_PROJET_CONCERTS_H

#pragma once

#include "../../Evenement.h"
#include <string>
#include <vector>

class Concerts : public Evenement {
private:
    std::vector<std::string> liste_artiste;
    std::string style;

public:
    Concerts(std::string nom, std::string date, std::string horaire,
             int duree, double prix, int place_disponible,
             int place_reservees, std::shared_ptr<Salles> salle,
             std::vector<std::string> liste_artiste, std::string style);
    void afficher() const override;
    std::string serialiser() const override;
    std::string getType() const override;

    std::vector<std::string> getListeArtiste() const;
    std::string getStyle() const;
};


#endif //INC_2CCPP_PROJET_CONCERTS_H
