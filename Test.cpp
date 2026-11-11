#include "Class/Evenements/Evenement.h"
#include "Class/Evenements/sous_Evenements/Concerts/Concerts.h"
#include "Class/Evenements/sous_Evenements/Theatres/Theatres.h"
#include "Class/Evenements/sous_Evenements/Films/Films.h"
#include "Class/Evenements/sous_Evenements/Fetes/Fetes.h"
#include "Class/Couleurs/Couleurs.h"
#include "Class/Salles/Salles.h"
#include "Class/Programme/Programme.h"
#include "Class/Conflit/Conflit.h"
#include "Class/Statistique/Statistique.h"
#include "Class/Sauvegarde/Sauvegarde.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

int nombre_reussis = 0;
int nombre_echecs = 0;

void verifier(bool condition, const std::string& message) {
    if (condition) {
        std::cout << "[OK]     " << message << std::endl;
        nombre_reussis++;
    } else {
        std::cout << "[ECHEC]  " << message << std::endl;
        nombre_echecs++;
    }
}

int main() {
    Programme programme;
    Couleurs::activer();

    // ---------- Creation des objets de test ----------
    auto salle_a = std::make_shared<Salles>("Grande Salle", 300);
    auto salle_b = std::make_shared<Salles>("Petite Salle", 80);
    auto salle_c = std::make_shared<Salles>("Salle Jazz", 120);

    // Evenement est abstraite -> on cree des sous-classes
    auto evenement_decembre = std::make_shared<Concerts>(
        "Concert de Noel", "20/12/2026", "20:00", 120, 35.0, 300, 0, salle_a,
        std::vector<std::string>{"Chorale de Tours"}, "Classique");
    auto evenement_novembre_soir = std::make_shared<Theatres>(
        "Theatre", "05/11/2026", "20:30", 90, 20.0, 80, 0, salle_b, 15, "Comedie");
    auto evenement_novembre_matin = std::make_shared<Films>(
        "Film du matin", "05/11/2026", "09:15", 110, 8.0, 120, 0, salle_c, 100, "Animation", 0);
    auto evenement_janvier = std::make_shared<Fetes>(
        "Fete du nouvel an", "15/01/2027", "21:00", 180, 15.0, 300, 0, salle_a, "Nouvel an");

    // ---------- Test des salles ----------
    std::cout << "\n===== TEST DES SALLES =====" << std::endl;

    verifier(programme.ajouter_salle(salle_a), "ajouter_salle : ajout de la salle A");
    verifier(programme.ajouter_salle(salle_b), "ajouter_salle : ajout de la salle B");
    verifier(programme.ajouter_salle(salle_c), "ajouter_salle : ajout de la salle C");
    verifier(!programme.ajouter_salle(salle_a), "ajouter_salle : refuse un doublon");
    verifier(!programme.ajouter_salle(nullptr), "ajouter_salle : refuse nullptr");

    verifier(programme.rechercher_salle(0) == salle_a, "rechercher_salle : id 0 -> salle A");
    verifier(programme.rechercher_salle(1) == salle_b, "rechercher_salle : id 1 -> salle B");
    verifier(programme.rechercher_salle(2) == salle_c, "rechercher_salle : id 2 -> salle C");
    verifier(programme.rechercher_salle(3) == nullptr, "rechercher_salle : id 3 hors limite -> nullptr");
    verifier(programme.rechercher_salle(-1) == nullptr, "rechercher_salle : id -1 -> nullptr");

    std::cout << "\n--- Affichage des salles ---" << std::endl;
    programme.afficher_salles();

    programme.supprimer_salle(salle_b);
    verifier(programme.rechercher_salle(2) == nullptr, "supprimer_salle : il reste 2 salles");
    verifier(programme.rechercher_salle(1) == salle_c, "supprimer_salle : la salle C a decale a l'id 1");

    programme.supprimer_salle(salle_b); // deja supprimee : ne doit rien casser
    verifier(programme.rechercher_salle(1) == salle_c, "supprimer_salle : supprimer 2 fois ne casse rien");

    // ---------- Test des evenements ----------
    std::cout << "\n===== TEST DES EVENEMENTS =====" << std::endl;

    verifier(programme.ajouter_evenement(evenement_decembre), "ajouter_evenement : decembre");
    verifier(programme.ajouter_evenement(evenement_novembre_soir), "ajouter_evenement : novembre soir");
    verifier(programme.ajouter_evenement(evenement_janvier), "ajouter_evenement : janvier");
    verifier(programme.ajouter_evenement(evenement_novembre_matin), "ajouter_evenement : novembre matin");
    verifier(!programme.ajouter_evenement(evenement_decembre), "ajouter_evenement : refuse un doublon");
    verifier(!programme.ajouter_evenement(nullptr), "ajouter_evenement : refuse nullptr");

    verifier(programme.rechercher_evenement(0) == evenement_decembre, "rechercher_evenement : id 0 -> decembre");
    verifier(programme.rechercher_evenement(3) == evenement_novembre_matin, "rechercher_evenement : id 3 -> novembre matin");
    verifier(programme.rechercher_evenement(4) == nullptr, "rechercher_evenement : id 4 hors limite -> nullptr");
    verifier(programme.rechercher_evenement(-1) == nullptr, "rechercher_evenement : id -1 -> nullptr");

    std::cout << "\n--- Affichage des evenements (avant tri) ---" << std::endl;
    programme.afficher_evenements();

    // ---------- Test du tri ----------
    std::cout << "\n===== TEST DU TRI PAR DATE =====" << std::endl;

    programme.trier_par_date();

    // Ordre attendu : novembre matin, novembre soir, decembre, janvier
    verifier(programme.rechercher_evenement(0) == evenement_novembre_matin, "trier_par_date : 1er = 05/11/2026 09:15");
    verifier(programme.rechercher_evenement(1) == evenement_novembre_soir, "trier_par_date : 2e  = 05/11/2026 20:30");
    verifier(programme.rechercher_evenement(2) == evenement_decembre, "trier_par_date : 3e  = 20/12/2026");
    verifier(programme.rechercher_evenement(3) == evenement_janvier, "trier_par_date : 4e  = 15/01/2027");

    std::cout << "\n--- Affichage des evenements (apres tri) ---" << std::endl;
    programme.afficher_evenements();

    // ---------- Suppression d'evenement ----------
    std::cout << "\n===== TEST SUPPRESSION D'EVENEMENT =====" << std::endl;

    programme.supprimer_evenement(evenement_decembre);
    verifier(programme.rechercher_evenement(3) == nullptr, "supprimer_evenement : il reste 3 evenements");
    verifier(programme.rechercher_evenement(2) == evenement_janvier, "supprimer_evenement : janvier a decale a l'id 2");

    programme.supprimer_evenement(evenement_decembre); // deja supprime
    verifier(programme.rechercher_evenement(2) == evenement_janvier, "supprimer_evenement : supprimer 2 fois ne casse rien");

    // ---------- Programme vide ----------
    std::cout << "\n===== TEST PROGRAMME VIDE =====" << std::endl;

    Programme programme_vide;
    programme_vide.afficher_salles();     // doit afficher "Aucune salle enregistree."
    programme_vide.afficher_evenements(); // doit afficher "Aucun evenement enregistre."
    programme_vide.trier_par_date();      // ne doit pas planter
    verifier(true, "trier_par_date sur une liste vide ne plante pas");

    // ---------- Resume ----------
    std::cout << "\n===== RESUME =====" << std::endl;
    std::cout << nombre_reussis << " tests reussis, " << nombre_echecs << " echecs." << std::endl;

    std::cout << "\n-----------------TEST-----------------" << std::endl;
    auto film = std::make_shared<Films>("Dune", "05/12/2026", "21:00", 180, 9.5, 80, 0,salle_a , 166, "SF", 12);
    programme.ajouter_evenement(film);
    film->afficher();
    std::cout << film->serialiser() << std::endl;
    std::cout << "\n-----------------TEST-----------------" << std::endl;

    // ---------- Petite verif Conflit + Statistique ----------
    std::cout << "\n===== VERIF CONFLIT / STAT =====" << std::endl;
    {
        auto salle = std::make_shared<Salles>("Grande Salle", 300);
        auto fete1 = std::make_shared<Fetes>("Fete 1", "14/11/2026", "20:00", 120, 10.0, 100, 0, salle, "Disco");
        auto fete2 = std::make_shared<Fetes>("Fete 2", "14/11/2026", "21:00", 60, 20.0, 100, 0, salle, "Rock");
        auto fete3 = std::make_shared<Fetes>("Fete 3", "14/11/2026", "22:00", 60, 30.0, 100, 0, salle, "Electro");

        verifier(Conflit::chevauche(*fete1, *fete2),  "Conflit : 21h pendant 20h-22h -> conflit");
        verifier(!Conflit::chevauche(*fete1, *fete3), "Conflit : 22h pile a la fin -> pas de conflit");

        Statistique<double> prix({10.0, 20.0, 30.0});
        verifier(prix.minimum() == 10.0, "Stat : minimum = 10");
        verifier(prix.maximum() == 30.0, "Stat : maximum = 30");
        verifier(prix.moyenne() == 20.0, "Stat : moyenne = 20");
    }

    // ---------- Verif Sauvegarde ----------
    std::cout << "\n===== VERIF SAUVEGARDE =====" << std::endl;
    {
        Sauvegarde sauvegarde("test_salles.txt", "test_evenements.txt");
        verifier(sauvegarde.sauvegarder(programme), "Sauvegarde : ecriture des fichiers");

        Programme recharge;
        verifier(sauvegarde.charger(recharge), "Sauvegarde : relecture des fichiers");
        verifier(recharge.rechercher_evenement(0)->serialiser()
                 == programme.rechercher_evenement(0)->serialiser(),
                 "Sauvegarde : le 1er evenement revient identique");
    }

    return nombre_echecs == 0 ? 0 : 1;
}