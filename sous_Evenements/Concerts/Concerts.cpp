//
// Created by jeanb on 06/11/2026.
//

#include "Concerts.h"
#include <ostream>
#include <iostream>

Concerts::Concerts(const std::string& titre,
                   const std::string& date,
                   int duree_minutes,
                   double prix,
                   int place_vendables,
                   const std::string& salle,
                   const std::vector<std::string>& liste_artiste,
                   const std::string& check_son_time,
                   int place_reservees)
    : Evenement(titre, date, duree_minutes, prix, place_vendables, salle, place_reservees),
      liste_artiste(liste_artiste),
      check_son_time(check_son_time)
{
}

std::string Concerts::type() const {
    return "CONCERT";
}

void Concerts::afficher() const {
    Evenement::afficher();
    std::cout << "  Artistes   : ";
    for (size_t i = 0; i < liste_artiste.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << liste_artiste[i];
    }
    std::cout << "\n  Check son  : " << check_son_time << "\n";
}

std::string Concerts::serialiser() const {
    std::string ligne = Evenement::serialiser();
    std::string artistes;
    for (size_t i = 0; i < liste_artiste.size(); ++i) {
        if (i > 0) artistes += ',';
        artistes += liste_artiste[i];
    }

    ligne += SEP + artistes;
    ligne += SEP + check_son_time;
    return ligne;
}

const std::vector<std::string>& Concerts::get_liste_artiste() const { return liste_artiste; }
const std::string& Concerts::get_check_son_time() const { return check_son_time; }