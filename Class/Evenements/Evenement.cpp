//
// Created by jeanb on 06/11/2026.
//

#include "Evenement.h"
#include "../Couleurs/Couleurs.h"
#include <iostream>
#include <ctime>
#include <sstream>
#include <stdexcept>

// fonction pour avoir des dates valide
bool validerDateStandard(int jour, int mois, int annee) {
    std::tm time_in = {};
    time_in.tm_mday = jour;
    time_in.tm_mon = mois - 1;   // Les mois vont de 0 (janvier) à 11 (décembre)
    time_in.tm_year = annee - 1900; // Les années se comptent depuis 1900

    // On fait une copie pour que mktime la modifie
    std::tm time_copy = time_in;
    std::mktime(&time_copy);

    // Si mktime a modifié les valeurs, la date était fausse
    return (time_copy.tm_mday == time_in.tm_mday &&
            time_copy.tm_mon == time_in.tm_mon &&
            time_copy.tm_year == time_in.tm_year);
}

Evenement::Evenement(std::string nom_, std::string date, std::string horaire,
            int duree_, double prix_, int place_disponible_,
            int place_reservees_, std::shared_ptr<Salles> salle_) {
    nom = nom_;

    //Vérif de la Date
    if (date.length() != 10) {
        throw std::invalid_argument("Erreur : Format de date incorrect (attendu JJ/MM/AAAA) : " + date);
    }
    int jour_  = std::stoi(date.substr(0, 2));
    int mois_  = std::stoi(date.substr(3, 2));
    int annee_ = std::stoi(date.substr(6, 4));

    if (validerDateStandard(jour_, mois_, annee_)) {
        jour = jour_;
        mois = mois_;
        annee = annee_;
    } else {
        throw std::invalid_argument("Erreur : La date \"" + date + "\" n'existe pas !");
    }

    //Vérif de l'heure
    if (horaire.length() != 5 || horaire[2] != ':') {
        throw std::invalid_argument("Erreur : Format d'horaire incorrect (attendu HH:MM) : " + horaire);
    }
    int heure_ = std::stoi(horaire.substr(0, 2));
    int minute_ = std::stoi(horaire.substr(3, 2));

    if (heure_ >= 0 && heure_ <= 23 && minute_ >= 0 && minute_ <= 59) {
        heure = heure_;
        minute = minute_;
    } else {
        throw std::invalid_argument("Erreur : L'horaire \"" + horaire + "\" est invalide !");
    }
    duree = duree_;
    prix = prix_;

    place_disponible = place_disponible_;
    place_reservees = place_reservees_;
    salle = salle_;

}


int Evenement::placeDisponible()const {
    return place_disponible - place_reservees;
}

void Evenement::reserver(int nombre_place) {
    if (nombre_place <= 0) {
        throw std::invalid_argument("Erreur : Le nombre de places à réserver doit être supérieur à 0.");
    }
    if (nombre_place > placeDisponible()) {
        throw std::runtime_error("Erreur : Pas assez de places disponibles ! Places restantes : " + std::to_string(placeDisponible()));
    }
    place_reservees += nombre_place;

    std::cout <<Couleurs::VERT<< "Reservation reussie de " << nombre_place << " place(s) pour l'evenement \"" << nom <<Couleurs::RESET << "\"" <<std::endl;
}

static std::string deuxChiffres(int valeur) {
    return (valeur < 10 ? "0" : "") + std::to_string(valeur);
}
std::string Evenement::serialiser()const{
    std::ostringstream prixTexte;
    prixTexte << prix;

    return getType() + ";" + nom
         + ";" + deuxChiffres(jour) + "/" + deuxChiffres(mois) + "/" + std::to_string(annee)
         + ";" + deuxChiffres(heure) + ":" + deuxChiffres(minute)
         + ";" + std::to_string(duree)
         + ";" + prixTexte.str()
         + ";" + std::to_string(place_disponible)
         + ";" + std::to_string(place_reservees)
         + ";" + (salle ? salle->getNom() : "");
}


void Evenement::afficher()const {
    std::cout << Couleurs::GRAS << Couleurs::BLEU << "+-- " << getType() << " : " << Couleurs::CYAN << nom << Couleurs::RESET << "\n";
    std::cout << Couleurs::BLEU << "|-- " << Couleurs::GRIS << "Date : " << Couleurs::RESET
              << (jour < 10 ? "0" : "") << jour << "/"
              << (mois < 10 ? "0" : "") << mois << "/" << annee
              << " a " << (heure < 10 ? "0" : "") << heure << ":" << (minute < 10 ? "0" : "") << minute << "\n";
    std::cout << Couleurs::BLEU << "|-- " << Couleurs::GRIS << "Prix : " << Couleurs::RESET << prix << " EUR\n";
    std::cout << Couleurs::BLEU << "+-- " << Couleurs::GRIS << "Places : " << Couleurs::RESET
              << Couleurs::VERT << placeDisponible() << " dispo" << Couleurs::RESET
              << " / " << place_reservees << " reservees\n";
}

int Evenement::getAnnee() const { return annee; }
int Evenement::getMois() const { return mois; }
int Evenement::getJour() const { return jour; }
int Evenement::getHeure() const { return heure; }
int Evenement::getMinute() const { return minute; }
std::string Evenement::getNom() const { return nom; }
int Evenement::getDuree() const { return duree; }
double Evenement::getPrix() const { return prix; }
int Evenement::getPlaceReservees() const { return place_reservees; }
std::shared_ptr<Salles> Evenement::getSalle() const { return salle; }
