cmake_minimum_required(VERSION 4.2.2)
project(2CCPP_Projet)

set(CMAKE_CXX_STANDARD 17)

add_executable(2CCPP_Projet Main.cpp
        Class/Evenements/Evenement.cpp
        Class/Evenements/sous_Evenements/Concerts/Concerts.cpp
        Class/Evenements/sous_Evenements/Fetes/Fetes.cpp
        Class/Evenements/sous_Evenements/Films/Films.cpp
        Class/Evenements/sous_Evenements/Prestations/Prestations.cpp
        Class/Evenements/sous_Evenements/Theatres/Theatres.cpp
        Class/Couleurs/Couleurs.cpp
        Class/Salles/Salles.cpp
        Class/Salles/Salles.h
        Class/Programme/Programme.cpp
        Class/Programme/Programme.h
        Class/Conflit/Conflit.cpp

)