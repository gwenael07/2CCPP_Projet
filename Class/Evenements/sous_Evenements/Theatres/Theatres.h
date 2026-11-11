//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_THEATRES_H
#define INC_2CCPP_PROJET_THEATRES_H


#pragma once

#include "../../Evenement.h"
#include <string>

class Theatres : public Evenement {
public:
    Theatres(const std::string& titre,
             const std::string& date,
             int duree_minutes,
             double prix,
             int place_vendables,
             std::shared_ptr<Salles> salle,
             int pause,
             const std::string& genre,
             int place_reservees = 0);

    std::string getType() const override;
    void afficher() const override;
    std::string serialiser() const override;

    int get_pause() const;
    const std::string& get_genre() const;

private:
    int pause;
    std::string genre;
};



#endif //INC_2CCPP_PROJET_THEATRES_H
