//
// Created by jeanb on 06/11/2026.
//

#include "Films.h"
#include <ostream>
#include <iostream>
#include <stdexcept>

Films::Films(const std::string& titre,
             const std::string& date,
             int duree_minutes,
             double prix,
             int place_vendables,
             const std::string& salle,
             int duree_projection,
             int age,
             int place_reservees)
    : Evenement(titre, date, duree_minutes, prix, place_vendables, salle, place_reservees),
      duree_projection(duree_projection),
      age(age)
{
    if (duree_projection <= 0 || duree_projection > duree_minutes)
        throw std::invalid_argument("le film doit tenir dans le creneau de la salle");
    if (age < 0)
        throw std::invalid_argument("age minimum negatif");
}

std::string Films::type() const {
    return "FILM";
}

void Films::afficher() const {
    Evenement::afficher();
    std::cout << "  Duree film : " << duree_projection << " min\n";
    if (age > 0)
        std::cout << "  Public     : interdit -" << age << " ans\n";
    else
        std::cout << "  Public     : tous publics\n";
}

std::string Films::serialiser() const {
    std::string ligne = Evenement::serialiser();
    ligne += SEP + std::to_string(duree_projection);
    ligne += SEP + std::to_string(age);
    return ligne;
}

int Films::get_duree_projection() const { return duree_projection; }
int Films::get_age() const { return age; }