//
// Created by jeanb on 06/11/2026.
//

#include "Films.h"
#include "../../../Couleurs/Couleurs.h"
#include <iostream>
#include <stdexcept>

Films::Films(std::string nom, std::string date, std::string horaire,
             int duree, double prix, int place_disponible,
             int place_reservees, std::shared_ptr<Salles> salle,
             int duree_projection, std::string genre, int limite_age)
    : Evenement(nom, date, horaire, duree, prix, place_disponible, place_reservees, salle),
      duree_projection(duree_projection),
      genre(genre),
      limite_age(limite_age)
{
    if (duree_projection <= 0 || duree_projection > duree) {
        throw std::invalid_argument("Erreur : Le film (" + std::to_string(duree_projection)
                                    + " min) doit tenir dans le creneau de la salle.");
    }
    if (limite_age < 0) {
        throw std::invalid_argument("Erreur : La limite d'age ne peut pas etre negative.");
    }
}

std::string Films::getType() const {
    return "Film";
}

void Films::afficher() const {
    Evenement::afficher();

    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Genre : " << Couleurs::RESET
              << genre << "\n";
    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Duree du film : " << Couleurs::RESET
              << duree_projection << " min\n";
    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Public : " << Couleurs::RESET;
    if (limite_age > 0)
        std::cout << Couleurs::ROUGE << "interdit aux moins de " << limite_age << " ans" << Couleurs::RESET << "\n";
    else
        std::cout << "tous publics\n";
}

std::string Films::serialiser() const {
    return Evenement::serialiser() + ";" + std::to_string(duree_projection)
         + ";" + genre + ";" + std::to_string(limite_age);
}

int Films::getDureeProjection() const { return duree_projection; }
std::string Films::getGenre() const { return genre; }
int Films::getLimiteAge() const { return limite_age; }
