//
// Created by jeanb on 06/11/2026.
//

#ifndef INC_2CCPP_PROJET_COULEURS_H
#define INC_2CCPP_PROJET_COULEURS_H


#pragma once
//Utilisation :   std::cout << Couleurs::VERT << "OK" << Couleurs::RESET << "\n";
namespace Couleurs {

    inline constexpr const char* RESET    = "\033[0m";
    inline constexpr const char* GRAS     = "\033[1m";
    inline constexpr const char* SOULIGNE = "\033[4m";

    inline constexpr const char* ROUGE    = "\033[31m";
    inline constexpr const char* VERT     = "\033[32m";
    inline constexpr const char* JAUNE    = "\033[33m";
    inline constexpr const char* BLEU     = "\033[34m";
    inline constexpr const char* MAGENTA  = "\033[35m";
    inline constexpr const char* CYAN     = "\033[36m";
    inline constexpr const char* GRIS     = "\033[90m";

    void activer();
}


#endif //INC_2CCPP_PROJET_COULEURS_H
