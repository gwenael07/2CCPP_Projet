cmake_minimum_required(VERSION 4.3)
project(2CCPP_Projet)

set(CMAKE_CXX_STANDARD 17)

add_executable(2CCPP_Projet Main.cpp
        Evenement.cpp
        sous_Evenements/Concerts/Concerts.cpp
        sous_Evenements/Fetes/Fetes.cpp
        sous_Evenements/Films/Films.cpp
        sous_Evenements/Prestations/Prestations.cpp
        sous_Evenements/Theatres/Theatres.cpp
        Couleurs/Couleurs.cpp

)