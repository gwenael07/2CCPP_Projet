//
// Sauvegarde : ecrit le programme dans des fichiers texte et le relit.
//
// Fichier des salles      : une ligne par salle      -> nom;capacite
// Fichier des evenements  : une ligne par evenement  -> ce que renvoie serialiser()
//   Type;nom;JJ/MM/AAAA;HH:MM;duree;prix;place_disponible;place_reservees;salle;...
//
// Au chargement, si UNE SEULE ligne est fausse :
//   -> on affiche le fichier, le numero de ligne et ce qui ne va pas
//   -> on ne garde RIEN (jamais un programme a moitie charge)
//

#ifndef INC_2CCPP_PROJET_SAUVEGARDE_H
#define INC_2CCPP_PROJET_SAUVEGARDE_H

#pragma once

#include "../Programme/Programme.h"
#include <memory>
#include <string>
#include <vector>

class Sauvegarde {
private:
    std::string cheminSalles;
    std::string cheminEvenements;

public:
    Sauvegarde(std::string cheminSalles = "Salle.txt",
               std::string cheminEvenements = "Evenement.txt");

    // --- ecriture ---
    bool sauvegarderSalles(Programme& programme);
    bool sauvegarderEvenements(Programme& programme);
    bool sauvegarder(Programme& programme);          // les deux d'un coup

    // --- lecture ---
    // Remplit "programme" seulement si TOUT est correct.
    // En cas d'erreur : affiche le probleme, renvoie false, "programme" n'est pas touche.
    bool charger(Programme& programme);

    // --- LE seul endroit qui connait tous les types d'evenements ---
    // Utilise par le chargement ET par le menu administrateur.
    // Ajouter un type = completer ces 2 fonctions dans Sauvegarde.cpp, rien d'autre.

    // ex: {"Concert", "Theatre", "Film", "Fete"}
    static std::vector<std::string> typesConnus();

    // les questions a poser pour les champs propres a un type
    // ex: "Film" -> {"duree du film (min)", "genre", "limite d'age"}
    static std::vector<std::string> champsSpecifiques(const std::string& type);

    // cree un evenement a partir de champs texte (meme ordre qu'une ligne du fichier)
    // lance une exception avec un message clair si un champ est faux
    static std::shared_ptr<Evenement> creerEvenement(const std::vector<std::string>& champs,
                                                     Programme& programme);

private:
    // etapes du chargement : elles lancent une exception a la 1re erreur
    void chargerSalles(Programme& programme);
    void chargerEvenements(Programme& programme);
};


#endif //INC_2CCPP_PROJET_SAUVEGARDE_H
