//
// Created by jeanb on 06/11/2026.
//

#include "Theatres.h"
#include "../../../Couleurs/Couleurs.h"
#include <iostream>
#include <stdexcept>

Theatres::Theatres(std::string nom, std::string date, std::string horaire,
                   int duree, double prix, int place_disponible,
                   int place_reservees, std::shared_ptr<Salles> salle,
                   int entracte, std::string genre)
    : Evenement(nom, date, horaire, duree, prix, place_disponible, place_reservees, salle),
      entracte(entracte),
      genre(genre)
{
    if (entracte < 0 || entracte >= duree) {
        throw std::invalid_argument("Erreur : Entracte de " + std::to_string(entracte)
                                    + " min incoherent avec la duree de la piece.");
    }
}

std::string Theatres::getType() const {
    return "Theatre";
}

void Theatres::afficher() const {
    Evenement::afficher();

    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Genre : " << Couleurs::RESET
              << genre << "\n";
    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Entracte : " << Couleurs::RESET;
    if (entracte > 0)
        std::cout << entracte << " min\n";
    else
        std::cout << "aucun\n";
}

std::string Theatres::serialiser() const {
    return Evenement::serialiser() + ";" + std::to_string(entracte) + ";" + genre;
}

int Theatres::getEntracte() const { return entracte; }
std::string Theatres::getGenre() const { return genre; }
