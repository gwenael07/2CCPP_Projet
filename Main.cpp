#include "Class/Evenements/Evenement.h"
#include "Class/Evenements/sous_Evenements/Concerts/Concerts.h"
#include "Class/Evenements/sous_Evenements/Theatres/Theatres.h"
#include "Class/Evenements/sous_Evenements/Films/Films.h"
#include "Class/Evenements/sous_Evenements/Fetes/Fetes.h"
#include "Class/Couleurs/Couleurs.h"
#include "Class/Salles/Salles.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>


int main() {
    Couleurs::activer();

    Salles salle{"George Legrand",150};
    std::cout<<salle.getNom()<<"/"<<salle.getCapacite()<<std::endl;
    salle.setNom("Lepetit");
    salle.setCapacite(200);
    std::cout<<salle.getNom()<<"/"<<salle.getCapacite()<<std::endl;
    salle.afficher();

    try {
        // Création d'une salle de test
        auto salleTest = std::make_shared<Salles>("Amphitheatre A", 150);

        // Test de la classe Evenement directement
        Evenement monEvt("Reunion de rentree", "15/11/2026", "14:00", 120, 12.0, 150, 10, salleTest);

        monEvt.afficher();
        monEvt.reserver(5);
        monEvt.afficher();

    }
    catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }

    return 0;
}