//
// Created by gwen on 11/11/2026.
//

#include "Programme.h"
#include "../Conflit/Conflit.h"
#include <algorithm>
#include <iostream>

Programme::Programme() = default;

bool Programme::ajouter_salle(std::shared_ptr<Salles> salle) {
    if (!salle) {
        return false;
    }
    if (std::find(liste_salles.begin(), liste_salles.end(), salle) != liste_salles.end()) {
        return false;
    }
    liste_salles.push_back(salle);
    return true;
}

bool Programme::supprimer_salle(std::shared_ptr<Salles> salle) {
    for (const auto& evenement : liste_evenements) {
        if (evenement->getSalle() == salle) {
            return false;
        }
    }
    liste_salles.erase(
        std::remove(liste_salles.begin(), liste_salles.end(), salle),
        liste_salles.end());
    return true;
}

std::shared_ptr<Salles> Programme::rechercher_salle(int id) {
    // The id is the position in the vector
    if (id < 0 || id >= static_cast<int>(liste_salles.size())) {
        return nullptr;
    }
    return liste_salles[id];
}

bool Programme::ajouter_evenement(std::shared_ptr<Evenement> evenement) {
    if (!evenement) {
        return false;
    }
    if (std::find(liste_evenements.begin(), liste_evenements.end(), evenement) != liste_evenements.end()) {
        return false;
    }
    if (std::find(liste_salles.begin(), liste_salles.end(), evenement->getSalle()) == liste_salles.end()) {
        return false;
    }
    if (Conflit::verifierConflit(*this, *evenement)) {
        return false;
    }
    liste_evenements.push_back(evenement);
    return true;
}

void Programme::supprimer_evenement(std::shared_ptr<Evenement> evenement) {
    liste_evenements.erase(
        std::remove(liste_evenements.begin(), liste_evenements.end(), evenement),
        liste_evenements.end());
}

std::shared_ptr<Evenement> Programme::rechercher_evenement(int id) {
    if (id < 0 || id >= static_cast<int>(liste_evenements.size())) {
        return nullptr;
    }
    return liste_evenements[id];
}

void Programme::trier_par_date() {
    std::sort(liste_evenements.begin(), liste_evenements.end(),
        [](const std::shared_ptr<Evenement>& premier,
           const std::shared_ptr<Evenement>& second) {
            if (premier->getAnnee() != second->getAnnee()) {
                return premier->getAnnee() < second->getAnnee();
            }
            if (premier->getMois() != second->getMois()) {
                return premier->getMois() < second->getMois();
            }
            if (premier->getJour() != second->getJour()) {
                return premier->getJour() < second->getJour();
            }
            if (premier->getHeure() != second->getHeure()) {
                return premier->getHeure() < second->getHeure();
            }
            return premier->getMinute() < second->getMinute();
        });
}

void Programme::afficher_salles() {
    if (liste_salles.empty()) {
        std::cout << "Aucune salle enregistree." << std::endl;
        return;
    }
    for (std::size_t i = 0; i < liste_salles.size(); ++i) {
        std::cout << "[" << i << "] ";
        liste_salles[i]->afficher();
    }
}

void Programme::afficher_evenements() {
    if (liste_evenements.empty()) {
        std::cout << "Aucun evenement enregistre." << std::endl;
        return;
    }
    for (std::size_t i = 0; i < liste_evenements.size(); ++i) {
        std::cout << "[" << i << "] ";
        liste_evenements[i]->afficher();
    }
}

Statistique<double> Programme::statistiquesPrix() {
    Statistique<double> stats;
    for (const auto& evenement : liste_evenements) {
        stats.ajouter(evenement->getPrix());
    }
    return stats;
}

Statistique<int> Programme::statistiquesFrequentation() {
    Statistique<int> stats;
    for (const auto& evenement : liste_evenements) {
        stats.ajouter(evenement->getPlaceReservees());
    }
    return stats;
}

Statistique<int> Programme::statistiquesDurees() {
    Statistique<int> stats;
    for (const auto& evenement : liste_evenements) {
        stats.ajouter(evenement->getDuree());
    }
    return stats;
}
