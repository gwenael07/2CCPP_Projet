#include "Conflit.h"
#include "../Evenements/Evenement.h"
#include "../Programme/Programme.h"

static long long debutEnMinutes(const Evenement& e) {
    long long jours = e.getAnnee() * 12 * 31
                    + e.getMois() * 31
                    + e.getJour();
    return jours * 24 * 60
         + e.getHeure() * 60
         + e.getMinute();
}
bool Conflit::chevauche(const Evenement& evenement1, const Evenement& evenement2) {
    if (evenement1.getSalle() != evenement2.getSalle()) {
        return false;
    }
    long long debut1 = debutEnMinutes(evenement1);
    long long fin1 = debut1 + evenement1.getDuree();
    long long debut2 = debutEnMinutes(evenement2);
    long long fin2 = debut2 + evenement2.getDuree();

    return debut1 < fin2 && debut2 < fin1;
}

bool Conflit::verifierConflit(Programme& programme, const Evenement& evenement) {
    for (int i = 0; programme.rechercher_evenement(i) != nullptr; ++i) {
        const Evenement& existant = *programme.rechercher_evenement(i);
        if (&existant == &evenement) {
            continue;
        }
        if (chevauche(existant, evenement)) {
            return true;
        }
    }
    return false;
}
