//
// Created by gwen on 11/11/2026.
//

#ifndef INC_2CCPP_PROJET_PROGRAMME_H
#define INC_2CCPP_PROJET_PROGRAMME_H
#include <memory>
#include <vector>
#include "../Salles/Salles.h"
#include "../Evenements/Evenement.h"
#include "../Statistique/Statistique.h"


class Salles;

class Programme {
private:
    std::vector<std::shared_ptr<Salles>> liste_salles;
    std::vector<std::shared_ptr<Evenement>> liste_evenements;
public:
    Programme();

    bool ajouter_salle(std::shared_ptr<Salles> salle);
    bool supprimer_salle(std::shared_ptr<Salles> salle);
    std::shared_ptr<Salles> rechercher_salle(int id);

    bool ajouter_evenement(std::shared_ptr<Evenement> evenement);
    void supprimer_evenement(std::shared_ptr<Evenement> evenement);
    std::shared_ptr<Evenement> rechercher_evenement(int id);

    void trier_par_date();
    void afficher_salles();
    void afficher_evenements();

    Statistique<double> statistiquesPrix();
    Statistique<int> statistiquesFrequentation();
    Statistique<int> statistiquesDurees();



};


#endif //INC_2CCPP_PROJET_PROGRAMME_H
