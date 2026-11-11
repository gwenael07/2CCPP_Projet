//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_FILMS_H
#define INC_2CCPP_PROJET_FILMS_H

#pragma once

#include "../../Evenement.h"
#include <string>

class Films : public Evenement {
private:
    int duree_projection;
    std::string genre;
    int limite_age;

public:
    Films(std::string nom, std::string date, std::string horaire,
          int duree, double prix, int place_disponible,
          int place_reservees, std::shared_ptr<Salles> salle,
          int duree_projection, std::string genre, int limite_age);

    void afficher() const override;
    std::string serialiser() const override;
    std::string getType() const override;

    int getDureeProjection() const;
    std::string getGenre() const;
    int getLimiteAge() const;
};

#endif //INC_2CCPP_PROJET_FILMS_H
