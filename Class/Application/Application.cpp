#include "Application.h"
#include "../Couleurs/Couleurs.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

const std::string Application::CODE_ADMIN_CHIFFRE = "VXSL";
const int Application::DECALAGE_CESAR = 3;
static std::string chiffrerCesar(const std::string& texte, int decalage) {
    std::string resultat;
    for (char c : texte) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>('A' + (c - 'A' + decalage) % 26);
        }
        resultat += c;
    }
    return resultat;
}
static void titre(const std::string& texte) {
    std::cout << "\n" << Couleurs::MAGENTA << Couleurs::GRAS << "===== " << texte << " ====="
              << Couleurs::RESET << "\n";
}
static void erreur(const std::string& texte) {
    std::cout << Couleurs::ROUGE << texte << Couleurs::RESET << "\n";
}
static void succes(const std::string& texte) {
    std::cout << Couleurs::VERT << texte << Couleurs::RESET << "\n";
}
static std::string enMinuscules(std::string texte) {
    for (char& c : texte) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return texte;
}
static bool dateValide(const std::string& d) {
    if (d.size() != 10 || d[2] != '/' || d[5] != '/') return false;
    for (int i : {0, 1, 3, 4, 6, 7, 8, 9})
        if (!std::isdigit(static_cast<unsigned char>(d[i]))) return false;
    int jour = std::stoi(d.substr(0, 2));
    int mois = std::stoi(d.substr(3, 2));
    int maxJour = 31;
    if (mois == 4 || mois == 6 || mois == 9 || mois == 11) maxJour = 30;
    if (mois == 2) maxJour = 29;
    return mois >= 1 && mois <= 12 && jour >= 1 && jour <= maxJour;
}
static bool horaireValide(const std::string& h) {
    if (h.size() != 5 || h[2] != ':') return false;
    for (int i : {0, 1, 3, 4})
        if (!std::isdigit(static_cast<unsigned char>(h[i]))) return false;
    return std::stoi(h.substr(0, 2)) <= 23 && std::stoi(h.substr(3, 2)) <= 59;
}

Application::Application()
    : sauvegarde("Salle.txt", "Evenement.txt"), enCours(false) {
}
void Application::lancer() {
    Couleurs::activer();
    titre("Chargement du programme");
    if (!sauvegarde.charger(programme)) {
        erreur("Corrigez le fichier puis relancez l'application.");
        return;
    }
    succes("Programme charge.");
    enCours = true;
    while (enCours) {
        menuPrincipal();
    }
}
void Application::quitter() {
    enregistrer();
    enCours = false;
    std::cout << "Au revoir !\n";
}
void Application::enregistrer() {
    if (sauvegarde.sauvegarder(programme)) {
        std::cout << Couleurs::GRIS << "(programme sauvegarde)" << Couleurs::RESET << "\n";
    }
}
std::string Application::lireTexte(const std::string& question) {
    while (true) {
        std::cout << Couleurs::CYAN << question << " : " << Couleurs::RESET;
        std::string reponse;
        if (!std::getline(std::cin, reponse)) {
            throw std::runtime_error("entree clavier fermee");
        }
        if (!reponse.empty() && reponse.back() == '\r') reponse.pop_back();
        if (reponse.find(';') != std::string::npos) {
            erreur("Le caractere ';' n'est pas autorise.");
            continue;
        }
        return reponse;
    }
}
int Application::lireEntier(const std::string& question) {
    while (true) {
        std::string reponse = lireTexte(question);
        try {
            std::size_t lus = 0;
            int valeur = std::stoi(reponse, &lus);
            if (lus == reponse.size()) return valeur;
        } catch (const std::exception&) {
        }
        erreur("Merci d'entrer un nombre entier.");
    }
}
double Application::lireReel(const std::string& question) {
    while (true) {
        std::string reponse = lireTexte(question);
        std::replace(reponse.begin(), reponse.end(), ',', '.');
        try {
            std::size_t lus = 0;
            double valeur = std::stod(reponse, &lus);
            if (lus == reponse.size()) return valeur;
        } catch (const std::exception&) {
        }
        erreur("Merci d'entrer un nombre (ex: 9.5).");
    }
}

void Application::menuPrincipal() {
    titre("PROGRAMMATION");
    std::cout << "1. Afficher le programme (par date)\n"
              << "2. Rechercher un evenement par titre\n"
              << "3. Reserver des places\n"
              << "4. Recettes totales\n"
              << "5. Salles les plus occupees\n"
              << "6. Statistiques (prix, frequentation, durees)\n"
              << "7. Administration\n"
              << "0. Quitter\n";
    try {
        switch (lireEntier("Votre choix")) {
            case 1: afficherProgramme(); break;
            case 2: rechercherParTitre(); break;
            case 3: reserverPlaces(); break;
            case 4: afficherRecettes(); break;
            case 5: afficherSallesOccupees(); break;
            case 6: afficherStatistiques(); break;
            case 7: if (authentification()) menuAdministration(); break;
            case 0: quitter(); break;
            default: erreur("Choix invalide.");
        }
    } catch (const std::exception& e) {
        erreur(std::string("Arret : ") + e.what());
        quitter();
    }
}
bool Application::authentification() {
    std::string code = lireTexte("Code administrateur (4 lettres)");
    if (chiffrerCesar(code, DECALAGE_CESAR) == CODE_ADMIN_CHIFFRE) {
        succes("Acces administrateur autorise.");
        return true;
    }
    erreur("Code incorrect.");
    return false;
}
void Application::menuAdministration() {
    bool continuer = true;
    while (continuer && enCours) {
        titre("ADMINISTRATION");
        std::cout << "1. Ajouter une salle\n"
                  << "2. Ajouter un evenement\n"
                  << "3. Afficher les salles\n"
                  << "0. Retour\n";
        switch (lireEntier("Votre choix")) {
            case 1: ajouterSalle(); break;
            case 2: ajouterEvenement(); break;
            case 3: programme.afficher_salles(); break;
            case 0: continuer = false; break;
            default: erreur("Choix invalide.");
        }
    }
}
void Application::afficherProgramme() {
    titre("Programme");
    programme.trier_par_date();
    programme.afficher_evenements();
}
void Application::rechercherParTitre() {
    std::string recherche = enMinuscules(lireTexte("Titre (ou un morceau du titre)"));
    titre("Resultats");
    int trouves = 0;
    for (int i = 0; programme.rechercher_evenement(i) != nullptr; ++i) {
        auto evenement = programme.rechercher_evenement(i);
        if (enMinuscules(evenement->getNom()).find(recherche) != std::string::npos) {
            std::cout << "[" << i << "] ";
            evenement->afficher();
            ++trouves;
        }
    }
    if (trouves == 0) {
        erreur("Aucun evenement trouve.");
    }
}
void Application::reserverPlaces() {
    programme.trier_par_date();
    titre("Reservation");
    programme.afficher_evenements();
    if (programme.rechercher_evenement(0) == nullptr) return;
    int id = lireEntier("Numero de l'evenement");
    auto evenement = programme.rechercher_evenement(id);
    if (evenement == nullptr) {
        erreur("Cet evenement n'existe pas.");
        return;
    }
    int nombre = lireEntier("Nombre de places");
    try {
        evenement->reserver(nombre);
        enregistrer();
    } catch (const std::exception& e) {
        erreur(e.what());
    }
}
void Application::afficherRecettes() {
    titre("Recettes");
    double total = 0;
    for (int i = 0; programme.rechercher_evenement(i) != nullptr; ++i) {
        auto evenement = programme.rechercher_evenement(i);
        double recette = evenement->getPrix() * evenement->getPlaceReservees();
        total += recette;
        std::cout << "  " << evenement->getNom() << " : " << recette << " EUR\n";
    }
    std::cout << Couleurs::GRAS << "TOTAL : " << Couleurs::VERT << total << " EUR"
              << Couleurs::RESET << "\n";
}
void Application::afficherSallesOccupees() {
    titre("Salles les plus occupees");
    struct Occupation {
        std::string nom;
        int nombreEvenements;
        int placesReservees;
    };
    std::vector<Occupation> occupations;
    for (int s = 0; programme.rechercher_salle(s) != nullptr; ++s) {
        auto salle = programme.rechercher_salle(s);
        Occupation o{salle->getNom(), 0, 0};
        for (int e = 0; programme.rechercher_evenement(e) != nullptr; ++e) {
            auto evenement = programme.rechercher_evenement(e);
            if (evenement->getSalle() == salle) {
                o.nombreEvenements++;
                o.placesReservees += evenement->getPlaceReservees();
            }
        }
        occupations.push_back(o);
    }
    if (occupations.empty()) {
        erreur("Aucune salle enregistree.");
        return;
    }
    std::sort(occupations.begin(), occupations.end(),
              [](const Occupation& a, const Occupation& b) {
                  return a.placesReservees > b.placesReservees;
              });
    for (std::size_t i = 0; i < occupations.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << Couleurs::GRAS << occupations[i].nom << Couleurs::RESET
                  << " : " << occupations[i].placesReservees << " places reservees, "
                  << occupations[i].nombreEvenements << " evenement(s)\n";
    }
}
void Application::afficherStatistiques() {
    titre("Statistiques");
    if (programme.rechercher_evenement(0) == nullptr) {
        erreur("Aucun evenement : pas de statistiques.");
        return;
    }
    Statistique<double> prix = programme.statistiquesPrix();
    Statistique<int> frequentation = programme.statistiquesFrequentation();
    Statistique<int> durees = programme.statistiquesDurees();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Prix          : min " << prix.minimum() << " | max " << prix.maximum()
              << " | moyenne " << prix.moyenne() << " EUR\n";
    std::cout << "  Frequentation : min " << frequentation.minimum() << " | max " << frequentation.maximum()
              << " | moyenne " << frequentation.moyenne() << " places\n";
    std::cout << "  Durees        : min " << durees.minimum() << " | max " << durees.maximum()
              << " | moyenne " << durees.moyenne() << " min\n";
    std::cout << std::defaultfloat;
}

void Application::ajouterSalle() {
    std::string nom = lireTexte("Nom de la salle");
    if (nom.empty()) {
        erreur("Le nom ne peut pas etre vide.");
        return;
    }
    for (int i = 0; programme.rechercher_salle(i) != nullptr; ++i) {
        if (programme.rechercher_salle(i)->getNom() == nom) {
            erreur("Cette salle existe deja.");
            return;
        }
    }
    int capacite = lireEntier("Capacite");
    if (capacite <= 0) {
        erreur("La capacite doit etre > 0.");
        return;
    }
    programme.ajouter_salle(std::make_shared<Salles>(nom, capacite));
    succes("Salle ajoutee.");
    enregistrer();
}

void Application::ajouterEvenement() {
    if (programme.rechercher_salle(0) == nullptr) {
        erreur("Ajoutez d'abord une salle.");
        return;
    }
    std::vector<std::string> types = Sauvegarde::typesConnus();
    std::cout << "Types disponibles :\n";
    for (std::size_t i = 0; i < types.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << types[i] << "\n";
    }
    int choixType = lireEntier("Type");
    while (choixType < 1 || choixType > static_cast<int>(types.size())) {
        erreur("Type invalide.");
        choixType = lireEntier("Type");
    }
    std::string type = types[choixType - 1];
    programme.afficher_salles();
    auto salle = programme.rechercher_salle(lireEntier("Numero de la salle"));
    while (salle == nullptr) {
        erreur("Cette salle n'existe pas.");
        salle = programme.rechercher_salle(lireEntier("Numero de la salle"));
    }
    std::string nom = lireTexte("Titre");
    while (nom.empty()) {
        erreur("Le titre ne peut pas etre vide.");
        nom = lireTexte("Titre");
    }
    std::string date = lireTexte("Date (JJ/MM/AAAA)");
    while (!dateValide(date)) {
        erreur("Date invalide (format JJ/MM/AAAA, et la date doit exister).");
        date = lireTexte("Date (JJ/MM/AAAA)");
    }
    std::string horaire = lireTexte("Horaire (HH:MM)");
    while (!horaireValide(horaire)) {
        erreur("Horaire invalide (format HH:MM, ex: 20:30).");
        horaire = lireTexte("Horaire (HH:MM)");
    }
    int duree = lireEntier("Duree d'occupation de la salle (min)");
    while (duree <= 0) {
        erreur("La duree doit etre > 0.");
        duree = lireEntier("Duree d'occupation de la salle (min)");
    }
    double prix = lireReel("Prix (EUR)");
    while (prix < 0) {
        erreur("Le prix ne peut pas etre negatif.");
        prix = lireReel("Prix (EUR)");
    }
    std::string questionPlaces = "Places a vendre (1 a " + std::to_string(salle->getCapacite()) + ")";
    int places = lireEntier(questionPlaces);
    while (places <= 0 || places > salle->getCapacite()) {
        erreur("Nombre de places invalide pour cette salle.");
        places = lireEntier(questionPlaces);
    }
    std::ostringstream prixTexte;
    prixTexte << prix;
    std::vector<std::string> champs = {
        type, nom, date, horaire, std::to_string(duree), prixTexte.str(),
        std::to_string(places), "0", salle->getNom()
    };
    for (const std::string& question : Sauvegarde::champsSpecifiques(type)) {
        champs.push_back(lireTexte(question));
    }
    try {
        auto evenement = Sauvegarde::creerEvenement(champs, programme);
        if (!programme.ajouter_evenement(evenement)) {
            erreur("Refuse : la salle est deja occupee a ce moment-la.");
            return;
        }
        succes(type + " \"" + evenement->getNom() + "\" ajoute au programme.");
        enregistrer();
    } catch (const std::exception& e) {
        erreur(std::string("Refuse : ") + e.what());
    }
}
