//
// Created by jeanb on 06/11/2026.
//

#include "Concerts.h"
#include "../../../Couleurs/Couleurs.h"
#include <iostream>
#include <stdexcept>

Concerts::Concerts(std::string nom, std::string date, std::string horaire,
                   int duree, double prix, int place_disponible,
                   int place_reservees, std::shared_ptr<Salles> salle,
                   std::vector<std::string> liste_artiste, std::string style)
    : Evenement(nom, date, horaire, duree, prix, place_disponible, place_reservees, salle),
      liste_artiste(liste_artiste),
      style(style)
{
    if (this->liste_artiste.empty()) {
        throw std::invalid_argument("Erreur : Un concert doit avoir au moins un artiste.");
    }
}

std::string Concerts::getType() const {
    return "Concert";
}

void Concerts::afficher() const {
    Evenement::afficher();

    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Artistes : " << Couleurs::RESET;
    for (std::size_t i = 0; i < liste_artiste.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << liste_artiste[i];
    }
    std::cout << "\n";
    std::cout << Couleurs::BLEU << "    > " << Couleurs::GRIS << "Style : " << Couleurs::RESET
              << style << "\n";
}

std::string Concerts::serialiser() const {
    std::string artistes;
    for (std::size_t i = 0; i < liste_artiste.size(); ++i) {
        if (i > 0) artistes += ",";
        artistes += liste_artiste[i];
    }
    return Evenement::serialiser() + ";" + artistes + ";" + style;
}

std::vector<std::string> Concerts::getListeArtiste() const { return liste_artiste; }
std::string Concerts::getStyle() const { return style; }
