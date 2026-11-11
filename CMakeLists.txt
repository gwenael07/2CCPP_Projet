cmake_minimum_required(VERSION 4.2)
project(2CCPP_Projet)

set(CMAKE_CXX_STANDARD 14)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX "cmake-build-")

include_directories(.)

add_executable(2CCPP_Projet
        Evenement.cpp
        Evenement.h
        sous_Evenements/Concerts/Concerts.cpp
        sous_Evenements/Concerts/Concerts.h
        sous_Evenements/Fetes/Fetes.cpp
        sous_Evenements/Fetes/Fetes.h
        sous_Evenements/Films/Films.cpp
        sous_Evenements/Films/Films.h
        sous_Evenements/Prestations/Prestations.cpp
        sous_Evenements/Prestations/Prestations.h
        sous_Evenements/Theatres/Theatres.cpp
        sous_Evenements/Theatres/Theatres.h
        Main.cpp
        Couleurs/Couleurs.cpp
        Couleurs/Couleurs.h)
