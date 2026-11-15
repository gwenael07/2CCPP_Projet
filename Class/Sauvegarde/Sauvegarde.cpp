//
// Sauvegarde : ecrit le programme dans des fichiers texte et le relit.
//

#include "Sauvegarde.h"
#include "../Couleurs/Couleurs.h"
#include "../Evenements/sous_Evenements/Concerts/Concerts.h"
#include "../Evenements/sous_Evenements/Theatres/Theatres.h"
#include "../Evenements/sous_Evenements/Films/Films.h"
#include "../Evenements/sous_Evenements/Fetes/Fetes.h"
#include "../Evenements/sous_Evenements/Prestations/Prestations.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

// =====================================================================
//  Petits outils pour lire une ligne
// =====================================================================

// "a;b;c" -> {"a", "b", "c"}
static std::vector<std::string> decouper(const std::string& ligne, char separateur) {
    std::vector<std::string> morceaux;
    std::string morceau;
    std::istringstream flux(ligne);
    while (std::getline(flux, morceau, separateur)) {
        morceaux.push_back(morceau);
    }
    // "a;b;" -> getline ne voit pas le dernier champ vide, on l'ajoute
    if (!ligne.empty() && ligne.back() == separateur) {
        morceaux.push_back("");
    }
    return morceaux;
}

// "120" -> 120   |   "12abc" ou "" -> erreur avec le nom du champ
static int lireEntier(const std::string& texte, const std::string& nomChamp) {
    try {
        std::size_t lus = 0;
        int valeur = std::stoi(texte, &lus);
        if (lus == texte.size()) {
            return valeur;
        }
    } catch (const std::exception&) {
        // on tombe sur l'erreur juste en dessous
    }
    throw std::runtime_error("le champ '" + nomChamp + "' vaut \"" + texte
                             + "\" mais doit etre un nombre entier");
}

// "9.5" -> 9.5
static double lireReel(const std::string& texte, const std::string& nomChamp) {
    try {
        std::size_t lus = 0;
        double valeur = std::stod(texte, &lus);
        if (lus == texte.size()) {
            return valeur;
        }
    } catch (const std::exception&) {
    }
    throw std::runtime_error("le champ '" + nomChamp + "' vaut \"" + texte
                             + "\" mais doit etre un nombre");
}

// Retrouve une salle du programme par son nom (nullptr si elle n'existe pas)
static std::shared_ptr<Salles> trouverSalle(Programme& programme, const std::string& nom) {
    for (int i = 0; programme.rechercher_salle(i) != nullptr; ++i) {
        if (programme.rechercher_salle(i)->getNom() == nom) {
            return programme.rechercher_salle(i);
        }
    }
    return nullptr;
}

// Erreur "propre" : on ajoute le nom du fichier et le numero de ligne au message
static std::runtime_error erreurLigne(const std::string& fichier, int numeroLigne,
                                      const std::string& message) {
    return std::runtime_error(fichier + ", ligne " + std::to_string(numeroLigne) + " : " + message);
}

// Ligne vide ou commentaire (# ...) -> on l'ignore (pratique pour editer a la main)
static bool ligneAIgnorer(const std::string& ligne) {
    // ligne vide ou avec seulement des espaces -> ignoree
    if (ligne.find_first_not_of(" \t") == std::string::npos) return true;
    return ligne[0] == '#';
}

// =====================================================================
//  Constructeur
// =====================================================================

Sauvegarde::Sauvegarde(std::string cheminSalles, std::string cheminEvenements)
    : cheminSalles(cheminSalles), cheminEvenements(cheminEvenements) {
}

// =====================================================================
//  ECRITURE
// =====================================================================

bool Sauvegarde::sauvegarderSalles(Programme& programme) {
    std::ofstream fichier(cheminSalles);
    if (!fichier) {
        std::cout << Couleurs::ROUGE << "Erreur : impossible d'ecrire dans " << cheminSalles
                  << Couleurs::RESET << std::endl;
        return false;
    }
    fichier << "# nom;capacite\n";
    for (int i = 0; programme.rechercher_salle(i) != nullptr; ++i) {
        auto salle = programme.rechercher_salle(i);
        fichier << salle->getNom() << ";" << salle->getCapacite() << "\n";
    }
    return true;
}

bool Sauvegarde::sauvegarderEvenements(Programme& programme) {
    std::ofstream fichier(cheminEvenements);
    if (!fichier) {
        std::cout << Couleurs::ROUGE << "Erreur : impossible d'ecrire dans " << cheminEvenements
                  << Couleurs::RESET << std::endl;
        return false;
    }
    fichier << "# Type;nom;date;horaire;duree;prix;places_vendables;places_reservees;salle;...\n";
    for (int i = 0; programme.rechercher_evenement(i) != nullptr; ++i) {
        // serialiser() est virtuelle -> chaque type ecrit sa propre ligne
        fichier << programme.rechercher_evenement(i)->serialiser() << "\n";
    }
    return true;
}

bool Sauvegarde::sauvegarder(Programme& programme) {
    return sauvegarderSalles(programme) && sauvegarderEvenements(programme);
}

// =====================================================================
//  LECTURE
// =====================================================================

bool Sauvegarde::charger(Programme& programme) {
    // 1er lancement : aucun fichier -> programme vide, ce n'est pas une erreur
    bool sallesExiste = std::ifstream(cheminSalles).good();
    bool evenementsExiste = std::ifstream(cheminEvenements).good();
    if (!sallesExiste && !evenementsExiste) {
        std::cout << Couleurs::JAUNE << "Aucune sauvegarde trouvee : programme vide."
                  << Couleurs::RESET << std::endl;
        return true;
    }

    // On charge dans un programme TEMPORAIRE.
    // Si une ligne est fausse, on jette tout : le vrai programme n'est jamais a moitie rempli.
    Programme temporaire;
    try {
        chargerSalles(temporaire);
        chargerEvenements(temporaire);
    } catch (const std::exception& erreur) {
        std::cout << Couleurs::ROUGE << Couleurs::GRAS << "Chargement impossible" << Couleurs::RESET
                  << Couleurs::ROUGE << "\n  " << erreur.what() << Couleurs::RESET << std::endl;
        return false;
    }

    programme = temporaire;   // tout est bon -> on remplace d'un coup
    return true;
}

void Sauvegarde::chargerSalles(Programme& programme) {
    std::ifstream fichier(cheminSalles);
    if (!fichier) {
        throw std::runtime_error("fichier introuvable : " + cheminSalles);
    }

    std::string ligne;
    int numeroLigne = 0;
    while (std::getline(fichier, ligne)) {
        ++numeroLigne;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();   // fichiers Windows
        if (ligneAIgnorer(ligne)) continue;

        try {
            std::vector<std::string> champs = decouper(ligne, ';');
            if (champs.size() != 2) {
                throw std::runtime_error("2 champs attendus (nom;capacite), "
                                         + std::to_string(champs.size()) + " trouves");
            }
            if (champs[0].empty()) {
                throw std::runtime_error("le nom de la salle est vide");
            }
            int capacite = lireEntier(champs[1], "capacite");
            if (capacite <= 0) {
                throw std::runtime_error("la capacite doit etre > 0");
            }
            if (trouverSalle(programme, champs[0]) != nullptr) {
                throw std::runtime_error("la salle \"" + champs[0] + "\" existe deja");
            }
            programme.ajouter_salle(std::make_shared<Salles>(champs[0], capacite));

        } catch (const std::exception& e) {
            throw erreurLigne(cheminSalles, numeroLigne, e.what());
        }
    }
}

// =====================================================================
//  TYPES D'EVENEMENTS : pour ajouter un type, c'est ici et seulement ici
// =====================================================================

std::vector<std::string> Sauvegarde::typesConnus() {
    return {"Concert", "Theatre", "Film", "Fete", "Prestation"};
}

std::vector<std::string> Sauvegarde::champsSpecifiques(const std::string& type) {
    if (type == "Concert") return {"artistes (separes par des virgules)", "style"};
    if (type == "Theatre") return {"entracte en minutes (0 = aucun)", "genre"};
    if (type == "Film")    return {"duree du film en minutes", "genre", "limite d'age (0 = tous publics)"};
    if (type == "Fete")    return {"genre"};
    if (type == "Prestation") return {"genre (ex: Atelier, Conference, Exposition)"};
    throw std::runtime_error("type d'evenement inconnu : \"" + type + "\"");
}

std::shared_ptr<Evenement> Sauvegarde::creerEvenement(const std::vector<std::string>& c,
                                                      Programme& programme) {
    if (c.size() < 9) {
        throw std::runtime_error("au moins 9 champs attendus, " + std::to_string(c.size()) + " trouves");
    }

    // --- partie commune a tous les evenements ---
    std::string type      = c[0];
    std::string nom       = c[1];
    std::string date      = c[2];
    std::string horaire   = c[3];
    int duree             = lireEntier(c[4], "duree");
    double prix           = lireReel(c[5], "prix");
    int placesVendables   = lireEntier(c[6], "places_vendables");
    int placesReservees   = lireEntier(c[7], "places_reservees");
    std::string nomSalle  = c[8];

    // bon nombre de champs pour ce type ? (lance une erreur si le type est inconnu)
    std::size_t attendus = 9 + champsSpecifiques(type).size();
    if (c.size() != attendus) {
        throw std::runtime_error(type + " : " + std::to_string(attendus) + " champs attendus, "
                                 + std::to_string(c.size()) + " trouves");
    }

    if (nom.empty()) {
        throw std::runtime_error("le nom de l'evenement est vide");
    }
    auto salle = trouverSalle(programme, nomSalle);
    if (salle == nullptr) {
        throw std::runtime_error("la salle \"" + nomSalle + "\" n'existe pas");
    }
    if (duree <= 0) {
        throw std::runtime_error("la duree doit etre > 0");
    }
    if (prix < 0) {
        throw std::runtime_error("le prix ne peut pas etre negatif");
    }
    if (placesVendables <= 0 || placesVendables > salle->getCapacite()) {
        throw std::runtime_error("places_vendables (" + std::to_string(placesVendables)
                                 + ") doit etre entre 1 et la capacite de la salle ("
                                 + std::to_string(salle->getCapacite()) + ")");
    }
    if (placesReservees < 0 || placesReservees > placesVendables) {
        throw std::runtime_error("places_reservees (" + std::to_string(placesReservees)
                                 + ") doit etre entre 0 et places_vendables ("
                                 + std::to_string(placesVendables) + ")");
    }

    // --- on cree le BON type grace au 1er champ ---
    if (type == "Concert") {
        return std::make_shared<Concerts>(nom, date, horaire, duree, prix,
            placesVendables, placesReservees, salle, decouper(c[9], ','), c[10]);
    }
    if (type == "Theatre") {
        return std::make_shared<Theatres>(nom, date, horaire, duree, prix,
            placesVendables, placesReservees, salle, lireEntier(c[9], "entracte"), c[10]);
    }
    if (type == "Film") {
        return std::make_shared<Films>(nom, date, horaire, duree, prix,
            placesVendables, placesReservees, salle,
            lireEntier(c[9], "duree_projection"), c[10], lireEntier(c[11], "limite_age"));
    }
    if (type == "Fete") {
        return std::make_shared<Fetes>(nom, date, horaire, duree, prix,
            placesVendables, placesReservees, salle, c[9]);
    }
    if (type == "Prestation") {
        return std::make_shared<Prestations>(nom, date, horaire, duree, prix,
            placesVendables, placesReservees, salle, c[9]);
    }
    throw std::runtime_error("type d'evenement inconnu : \"" + type + "\"");
}

// =====================================================================
//  Chargement des evenements
// =====================================================================

void Sauvegarde::chargerEvenements(Programme& programme) {
    std::ifstream fichier(cheminEvenements);
    if (!fichier) {
        throw std::runtime_error("fichier introuvable : " + cheminEvenements);
    }

    std::string ligne;
    int numeroLigne = 0;
    while (std::getline(fichier, ligne)) {
        ++numeroLigne;
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();   // fichiers Windows
        if (ligneAIgnorer(ligne)) continue;

        try {
            std::shared_ptr<Evenement> evenement = creerEvenement(decouper(ligne, ';'), programme);

            // ajouter_evenement refuse les doublons et les conflits de salle
            if (!programme.ajouter_evenement(evenement)) {
                throw std::runtime_error("\"" + evenement->getNom()
                                         + "\" est en conflit avec un autre evenement de la salle "
                                         + evenement->getSalle()->getNom());
            }
        } catch (const std::exception& e) {
            // les erreurs des constructeurs (date impossible...) arrivent aussi ici
            throw erreurLigne(cheminEvenements, numeroLigne, e.what());
        }
    }
}
