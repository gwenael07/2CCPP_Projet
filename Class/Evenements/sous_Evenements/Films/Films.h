//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_FILMS_H
#define INC_2CCPP_PROJET_FILMS_H

#pragma once

#include "../../Evenement.h"
#include <string>

class Films : public Evenement {
public:
    Films(const std::string& titre,
          const std::string& date,
          int duree_minutes,
          double prix,
          int place_vendables,
          std::shared_ptr<Salles> salle,
          int duree_projection,
          int age,
          int place_reservees = 0);

    std::string getType() const override;
    void afficher() const override;
    std::string serialiser() const override;

    int get_duree_projection() const;
    int get_age() const;

private:
    int duree_projection;
    int age;
};

#endif //INC_2CCPP_PROJET_FILMS_H
