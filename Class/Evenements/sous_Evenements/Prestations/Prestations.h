//
// Created by jeanb on 15/11/2026.
//
// NOUVEAU TYPE D'EVENEMENT (ajoute en fin de projet, comme demande par le sujet)
// Une prestation = un Evenement + un genre (ex: "Atelier", "Conference", "Exposition")
//

#ifndef INC_2CCPP_PROJET_PRESTATIONS_H
#define INC_2CCPP_PROJET_PRESTATIONS_H

#pragma once

#include "../../Evenement.h"
#include <string>

class Prestations : public Evenement {
private:
    std::string genre;

public:
    Prestations(std::string nom, std::string date, std::string horaire,
                int duree, double prix, int place_disponible,
                int place_reservees, std::shared_ptr<Salles> salle,
                std::string genre);

    void afficher() const override;
    std::string serialiser() const override;
    std::string getType() const override;

    std::string getGenre() const;
};

#endif //INC_2CCPP_PROJET_PRESTATIONS_H
