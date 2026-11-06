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
public:
    Concerts(const std::string& titre,
             const std::string& date,
             int duree_minutes,
             double prix,
             int place_vendables,
             const std::string& salle,
             const std::vector<std::string>& liste_artiste,
             const std::string& check_son_time,
             int place_reservees = 0);

    std::string type() const override;
    void afficher() const override;
    std::string serialiser() const override;

    const std::vector<std::string>& get_liste_artiste() const;
    const std::string& get_check_son_time() const;

private:
    std::vector<std::string> liste_artiste;
    std::string check_son_time;
};


#endif //INC_2CCPP_PROJET_CONCERTS_H
