//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_EVENEMENT_H
#define INC_2CCPP_PROJET_EVENEMENT_H
#pragma once
#include <memory>

#include "../Salles/Salles.h"
#include <string>

class Evenement {
private:
    std::string nom;

    int annee;
    int mois;
    int jour;
    int heure;
    int minute;

    int duree;
    double prix;

    int place_disponible;
    int place_reservees;
    std::shared_ptr<Salles> salle;

public:
    // date = "09/11/2026"
    // horaire = "15:51"
    Evenement(std::string nom, std::string date, std::string horaire,
            int duree, double prix, int place_disponible,
            int place_reservees, std::shared_ptr<Salles> salle);
    void reserver(int nombre_place);
    int placeDisponible()const;

    int getAnnee() const;
    int getMois() const;
    int getJour() const;
    int getHeure() const;
    int getMinute() const;
    
    virtual void afficher()const;
    virtual std::string serialiser()const;
    virtual std::string getType()const;



};


#endif //INC_2CCPP_PROJET_EVENEMENT_H
