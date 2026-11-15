//
// Created by jeanb on 15/11/2026.
//

#include "Prestations.h"
#include "../../../Couleurs/Couleurs.h"
#include <iostream>

Prestations::Prestations(std::string nom, std::string date, std::string horaire,
                         int duree, double prix, int place_disponible,
                         int place_reservees, std::shared_ptr<Salles> salle,
                         std::string genre)
    : Evenement(nom, date, horaire, duree, prix, place_disponible, place_reservees, salle),
      genre(genre)
{
}

std::string Prestations::getType() const {
    return "Prestation";
}

void Prestations::afficher() const {
    Evenement::afficher();

    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Genre : " << Couleurs::RESET
              << genre << "\n";
}

std::string Prestations::serialiser() const {
    return Evenement::serialiser() + ";" + genre;
}

std::string Prestations::getGenre() const { return genre; }
