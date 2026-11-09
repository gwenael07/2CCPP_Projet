//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_EVENEMENT_H
#define INC_2CCPP_PROJET_EVENEMENT_H
#include <ostream>


#pragma once

#include <string>

class Evenement {
public:
    //separateur des champs fichier sauvegarde
    static constexpr char SEP = ';';

    Evenement(const std::string& titre,
              const std::string& date,
              int duree_minutes,
              double prix,
              int place_vendables,
              const std::string& salle,
              int place_reservees = 0);

    virtual ~Evenement() = default;
    virtual std::string type() const = 0;
    virtual void afficher() const;
    virtual std::string serialiser() const;

    bool reserver(int nb);
    int places_restantes() const;
    bool chevauche(const Evenement& autre) const;

    const std::string& get_titre() const;
    const std::string& get_date() const;
    int get_duree_minutes() const;
    double get_prix() const;
    int get_place_vendables() const;
    int get_place_reservees() const;
    const std::string& get_salle() const;
    double recette() const;

protected:
    std::string titre;
    std::string date;
    int duree_minutes;
    double prix;
    int place_vendables;
    int place_reservees;
    std::string salle;

    static std::string nombre_en_texte(double valeur);

private:
    long long debut;//date convertie en minutes
    static long long date_en_minutes(const std::string& date);
};


#endif //INC_2CCPP_PROJET_EVENEMENT_H
