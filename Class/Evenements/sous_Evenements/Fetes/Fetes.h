//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_FETES_H
#define INC_2CCPP_PROJET_FETES_H


#pragma once

#include "../../Evenement.h"
#include <string>

class Fetes : public Evenement {
public:
    Fetes(const std::string& titre,
          const std::string& date,
          int duree_minutes,
          double prix,
          int place_vendables,
          std::shared_ptr<Salles> salle,
          const std::string& genre,
          int place_reservees = 0);

    std::string getType() const override;
    void afficher() const override;
    std::string serialiser() const override;

    const std::string& get_genre() const;

private:
    std::string genre;
};



#endif //INC_2CCPP_PROJET_FETES_H
