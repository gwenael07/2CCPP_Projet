//
// Created by jeanb on 06/11/2026.
//

#include "Fetes.h"
#include <iostream>

Fetes::Fetes(const std::string& titre,
             const std::string& date,
             int duree_minutes,
             double prix,
             int place_vendables,
             const std::string& salle,
             const std::string& genre,
             int place_reservees)
    : Evenement(titre, date, duree_minutes, prix, place_vendables, salle, place_reservees),
      genre(genre)
{
}

std::string Fetes::type() const {
    return "FETE";
}

void Fetes::afficher() const {
    Evenement::afficher();
    std::cout << "  Genre      : " << genre << "\n";
}

std::string Fetes::serialiser() const {
    std::string ligne = Evenement::serialiser();
    ligne += SEP + genre;
    return ligne;
}

const std::string& Fetes::get_genre() const { return genre; }
