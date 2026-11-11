//
// Created by jeanb on 06/11/2026.
//

#include "Fetes.h"
#include "../../../Couleurs/Couleurs.h"
#include <iostream>

Fetes::Fetes(std::string nom, std::string date, std::string horaire,
             int duree, double prix, int place_disponible,
             int place_reservees, std::shared_ptr<Salles> salle,
             std::string genre)
    : Evenement(nom, date, horaire, duree, prix, place_disponible, place_reservees, salle),
      genre(genre)
{
}

std::string Fetes::getType() const {
    return "Fete";
}

void Fetes::afficher() const {
    Evenement::afficher();

    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Genre : " << Couleurs::RESET
              << genre << "\n";
}

std::string Fetes::serialiser() const {
    return Evenement::serialiser() + ";" + genre;
}

std::string Fetes::getGenre() const { return genre; }
