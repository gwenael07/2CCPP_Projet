#ifndef INC_2CCPP_PROJET_STATISTIQUE_H
#define INC_2CCPP_PROJET_STATISTIQUE_H

#pragma once

#include <stdexcept>
#include <vector>

template <typename T>
class Statistique {
private:
    std::vector<T> valeur;

public:
    Statistique() = default;
    explicit Statistique(const std::vector<T>& valeurs) : valeur(valeurs) {}

    void ajouter(T v) {
        valeur.push_back(v);
    }

    bool estVide() const {
        return valeur.empty();
    }

    int nombre() const {
        return static_cast<int>(valeur.size());
    }

    T minimum() const {
        verifierNonVide();
        T plusPetit = valeur[0];
        for (const T& v : valeur) {
            if (v < plusPetit) plusPetit = v;
        }
        return plusPetit;
    }

    T maximum() const {
        verifierNonVide();
        T plusGrand = valeur[0];
        for (const T& v : valeur) {
            if (v > plusGrand) plusGrand = v;
        }
        return plusGrand;
    }

    double moyenne() const {
        verifierNonVide();
        double somme = 0;
        for (const T& v : valeur) {
            somme += v;
        }
        return somme / valeur.size();
    }

private:
    void verifierNonVide() const {
        if (valeur.empty()) {
            throw std::runtime_error("Erreur : Aucune valeur pour calculer une statistique.");
        }
    }
};

#endif //INC_2CCPP_PROJET_STATISTIQUE_H
