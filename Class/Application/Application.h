#ifndef INC_2CCPP_PROJET_APPLICATION_H
#define INC_2CCPP_PROJET_APPLICATION_H

#pragma once

#include "../Programme/Programme.h"
#include "../Sauvegarde/Sauvegarde.h"
#include <string>

class Application {
private:
    Programme programme;
    Sauvegarde sauvegarde;
    bool enCours;
    static const std::string CODE_ADMIN_CHIFFRE;
    static const int DECALAGE_CESAR;

public:
    Application();

    void lancer();
    void quitter();

private:
    void menuPrincipal();
    void menuAdministration();
    bool authentification();

    void afficherProgramme();
    void rechercherParTitre();
    void reserverPlaces();
    void afficherRecettes();
    void afficherSallesOccupees();
    void afficherStatistiques();

    void ajouterSalle();
    void ajouterEvenement();

    std::string lireTexte(const std::string& question);
    int lireEntier(const std::string& question);
    double lireReel(const std::string& question);
    void enregistrer();
};


#endif //INC_2CCPP_PROJET_APPLICATION_H
