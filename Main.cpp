// Regarde c'es plein de test pour prouver que ça marche

#include "Evenement.h"
#include "sous_Evenements/Concerts/Concerts.h"
#include "sous_Evenements/Theatres/Theatres.h"
#include "sous_Evenements/Films/Films.h"
#include "sous_Evenements/Fetes/Fetes.h"
#include "Couleurs/Couleurs.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

static void titre(const std::string& t) {
    std::cout << "\n" << Couleurs::MAGENTA << Couleurs::GRAS
              << "========== " << t << " ==========" << Couleurs::RESET << "\n";
}

static std::string resultat(bool ok) {
    return ok ? std::string(Couleurs::VERT) + "OK" + Couleurs::RESET
              : std::string(Couleurs::ROUGE) + "REFUSE" + Couleurs::RESET;
}

static std::string collision(bool c) {
    return c ? std::string(Couleurs::ROUGE) + "COLLISION" + Couleurs::RESET
             : std::string(Couleurs::VERT) + "ok" + Couleurs::RESET;
}

int main() {
    Couleurs::activer();
    std::vector<std::unique_ptr<Evenement>> programme;

    programme.push_back(std::make_unique<Concerts>(
        "Nuit Jazz", "2026-11-14 20:30", 120, 25, 300, "Grande Salle",
        std::vector<std::string>{"Miles Quartet", "Ella Trio"}, "17:00-18:30"));
    programme.push_back(std::make_unique<Theatres>(
        "Le Misanthrope", "2026-11-15 19:00", 150, 18, 150, "Studio", 20, "Comedie"));
    programme.push_back(std::make_unique<Films>(
        "Dune", "2026-11-16 21:00", 180, 9.5, 80, "Salle 3", 166, 12));
    programme.push_back(std::make_unique<Fetes>(
        "Soiree 80s", "2026-12-31 22:00", 300, 15, 400, "Grande Salle", "Annees 80"));

    //POLYMORPHISME
    titre("1. Affichage du programme");
    for (const auto& e : programme) {
        e->afficher();
        std::cout << "\n";
    }

    //SERIALISATION
    titre("2. Lignes de sauvegarde");
    for (const auto& e : programme)
        std::cout << e->serialiser() << "\n";

    //RESERVATIONS
    titre("3. Reservations sur 'Dune' (80 places)");
    Evenement& dune = *programme[2];
    std::cout << "Reserver 50 -> " << resultat(dune.reserver(50)) << "\n";
    std::cout << "Reserver 25 -> " << resultat(dune.reserver(25)) << "\n";
    std::cout << "Reserver 10 -> " << resultat(dune.reserver(10))<< "   (il n'en reste que " << dune.places_restantes() << ")\n";
    std::cout << "Recette Dune : " << dune.recette() << " EUR\n";

    //COLLISIONS
    titre("4. Collisions");
    Concerts chevauchant("Jam Session", "2026-11-14 21:00", 60, 10, 100, "Grande Salle",{"Les Potes"}, "19:00-20:00");
    Concerts autreSalle("Jam Session", "2026-11-14 21:00", 60, 10, 100, "Studio",{"Les Potes"}, "19:00-20:00");
    Concerts justeApres("After Jazz", "2026-11-14 22:30", 60, 10, 100, "Grande Salle",{"DJ"}, "21:00-21:30");

    std::cout << "Nuit Jazz (20:30-22:30) vs Jam 21:00 meme salle  -> "<< collision(programme[0]->chevauche(chevauchant)) << "\n";
    std::cout << "Nuit Jazz vs Jam 21:00 autre salle                -> "<< collision(programme[0]->chevauche(autreSalle)) << "\n";
    std::cout << "Nuit Jazz vs After 22:30 (commence pile a la fin) -> "<< collision(programme[0]->chevauche(justeApres)) << "\n";

    //DONNEES INVALIDES
    titre("5. Donnees invalides");
    try {
        Films f("Mauvais", "2026-02-30 20:00", 120, 8, 50, "Salle 3", 100, 0);
    } catch (const std::invalid_argument& ex) {
        std::cout << Couleurs::ROUGE << "Refuse : " << Couleurs::RESET << ex.what() << "\n";
    }
    try {
        Theatres t("Mauvais", "2026-11-20 20:00", 120, -5, 50, "Studio", 10, "Drame");
    } catch (const std::invalid_argument& ex) {
        std::cout << Couleurs::ROUGE << "Refuse : " << Couleurs::RESET << ex.what() << "\n";
    }
    try {
        Films f("Mauvais", "20/11/2026", 120, 8, 50, "Salle 3", 100, 0);
    } catch (const std::invalid_argument& ex) {
        std::cout << Couleurs::ROUGE << "Refuse : " << Couleurs::RESET << ex.what() << "\n";
    }

    return 0;
}