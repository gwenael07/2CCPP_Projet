//
// Created by gwen on 09/11/2026.
//

#include "Salles.h"
#include "../Couleurs/Couleurs.h"

#include <iostream>
#include <ostream>

Salles::Salles(std::string nom_, int capacite) {
    this->nom = nom_;
    this->capacite = capacite;
}

std::string Salles::getNom() {
    return this->nom;
}

int Salles::getCapacite() {
    return this->capacite;
}

void Salles::setCapacite(int new_capacite) {
    this->capacite = new_capacite;
}

void Salles::setNom(std::string new_nom_) {
    this->nom = new_nom_;
}

void Salles::afficher() {
    std::cout << Couleurs::GRAS << Couleurs::GRIS << "|--- " << Couleurs::BLEU <<"Salle "<< this->nom << Couleurs::RESET;
    std::cout << Couleurs::GRIS << " | " << Couleurs::VERT << "Capacite : " << Couleurs::RESET
              << Couleurs::JAUNE << this->capacite << " places" << Couleurs::RESET;
    std::cout << Couleurs::GRAS << Couleurs::GRIS <<" ---|"<<Couleurs::RESET<<std::endl;
}


