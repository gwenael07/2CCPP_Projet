//
// Created by jeanb on 06/11/2026.
//

#include "Theatres.h"
#include <iostream>
#include <stdexcept>

Theatres::Theatres(const std::string& titre,
                   const std::string& date,
                   int duree_minutes,
                   double prix,
                   int place_vendables,
                   const std::string& salle,
                   int pause,
                   const std::string& genre,
                   int place_reservees)
    : Evenement(titre, date, duree_minutes, prix, place_vendables, salle, place_reservees),
      pause(pause),
      genre(genre)
{
    if (pause < 0 || pause >= duree_minutes)
        throw std::invalid_argument("pause incoherente avec la duree");
}

std::string Theatres::type() const {
    return "THEATRE";
}

void Theatres::afficher() const {
    Evenement::afficher();
    std::cout << "  Genre      : " << genre << "\n";
    if (pause > 0)
        std::cout << "  Entracte   : " << pause << " min\n";
    else
        std::cout << "  Entracte   : aucun\n";
}

std::string Theatres::serialiser() const {
    std::string ligne = Evenement::serialiser();
    ligne += SEP + std::to_string(pause);
    ligne += SEP + genre;
    return ligne;
}

int Theatres::get_pause() const { return pause; }
const std::string& Theatres::get_genre() const { return genre; }