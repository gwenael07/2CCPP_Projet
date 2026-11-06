//
// Created by jeanb on 06/11/2026.
//

#include "Evenement.h"
#include "Couleurs/Couleurs.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Evenement::Evenement(const std::string& titre,
                     const std::string& date,
                     int duree_minutes,
                     double prix,
                     int place_vendables,
                     const std::string& salle,
                     int place_reservees)
    : titre(titre),
      date(date),
      duree_minutes(duree_minutes),
      prix(prix),
      place_vendables(place_vendables),
      place_reservees(place_reservees),
      salle(salle),
      debut(date_en_minutes(date))   //exception si date mauvaise
{
    if (titre.empty())
        throw std::invalid_argument("le titre est vide");
    if (salle.empty())
        throw std::invalid_argument("la salle est vide");
    if (duree_minutes <= 0)
        throw std::invalid_argument("la duree doit etre > 0");
    if (prix < 0)
        throw std::invalid_argument("le prix ne peut pas etre negatif");
    if (place_vendables <= 0)
        throw std::invalid_argument("le nombre de places vendables doit etre > 0");
    if (place_reservees < 0 || place_reservees > place_vendables)
        throw std::invalid_argument("places reservees incoherentes");
}

void Evenement::afficher() const {
    const char* couleurPlaces = Couleurs::VERT;
    if (places_restantes() == 0)
        couleurPlaces = Couleurs::ROUGE;
    else if (places_restantes() * 10 < place_vendables)
        couleurPlaces = Couleurs::JAUNE;

    std::cout << Couleurs::CYAN << Couleurs::GRAS << "[" << type() << "] " << Couleurs::RESET
              << Couleurs::GRAS << titre << Couleurs::RESET << "\n"
              << Couleurs::GRIS << "  Date       : " << Couleurs::RESET
              << date << " (" << duree_minutes << " min)\n"
              << Couleurs::GRIS << "  Salle      : " << Couleurs::RESET << salle << "\n"
              << Couleurs::GRIS << "  Prix       : " << Couleurs::RESET
              << nombre_en_texte(prix) << " EUR\n"
              << Couleurs::GRIS << "  Places     : " << Couleurs::RESET
              << couleurPlaces << place_reservees << "/" << place_vendables
              << " (" << places_restantes() << " restantes)" << Couleurs::RESET << "\n";
}

std::string Evenement::serialiser() const {
    return type() + SEP + titre + SEP + date
         + SEP + std::to_string(duree_minutes)
         + SEP + nombre_en_texte(prix)
         + SEP + std::to_string(place_vendables)
         + SEP + std::to_string(place_reservees)
         + SEP + salle;
}
bool Evenement::reserver(int nb) {
    if (nb <= 0 || nb > places_restantes())
        return false;
    place_reservees += nb;
    return true;
}
int Evenement::places_restantes() const {
    return place_vendables - place_reservees;
}
double Evenement::recette() const {
    return prix * place_reservees;
}
bool Evenement::chevauche(const Evenement& autre) const {
    if (salle != autre.salle)
        return false;

    long long finA = debut + duree_minutes;
    long long finB = autre.debut + autre.duree_minutes;
    return debut < finB && autre.debut < finA;
}

const std::string& Evenement::get_titre() const { return titre; }
const std::string& Evenement::get_date() const { return date; }
int Evenement::get_duree_minutes() const { return duree_minutes; }
double Evenement::get_prix() const { return prix; }
int Evenement::get_place_vendables() const { return place_vendables; }
int Evenement::get_place_reservees() const { return place_reservees; }
const std::string& Evenement::get_salle() const { return salle; }

std::string Evenement::nombre_en_texte(double valeur) {
    std::ostringstream oss;
    oss << valeur;
    return oss.str();
}

//tout ça pour faire marcher les horloges et mettre les pendules a l'heure XD
long long Evenement::date_en_minutes(const std::string& d) {
    if (d.size() != 16 || d[4] != '-' || d[7] != '-' || d[10] != ' ' || d[13] != ':')
        throw std::invalid_argument("date \"" + d + "\" invalide (format attendu AAAA-MM-JJ HH:MM)");

    for (int i : {0, 1, 2, 3, 5, 6, 8, 9, 11, 12, 14, 15})
        if (!std::isdigit(static_cast<unsigned char>(d[i])))
            throw std::invalid_argument("date \"" + d + "\" invalide (chiffre attendu)");

    int an    = std::stoi(d.substr(0, 4));
    int mois  = std::stoi(d.substr(5, 2));
    int jour  = std::stoi(d.substr(8, 2));
    int heure = std::stoi(d.substr(11, 2));
    int min   = std::stoi(d.substr(14, 2));

    static const int joursParMois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bissextile = (an % 4 == 0 && an % 100 != 0) || an % 400 == 0;

    if (mois < 1 || mois > 12)
        throw std::invalid_argument("date \"" + d + "\" : mois invalide");
    int maxJour = joursParMois[mois - 1] + (mois == 2 && bissextile ? 1 : 0);
    if (jour < 1 || jour > maxJour)
        throw std::invalid_argument("date \"" + d + "\" : jour invalide");
    if (heure > 23 || min > 59)
        throw std::invalid_argument("date \"" + d + "\" : heure invalide");

    int y = an - (mois <= 2 ? 1 : 0);
    int era = y / 400;
    int yoe = y - era * 400;
    int doy = (153 * (mois + (mois > 2 ? -3 : 9)) + 2) / 5 + jour - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    long long jours = static_cast<long long>(era) * 146097 + doe - 719468;

    return jours * 24 * 60 + heure * 60 + min;
}