cmake_minimum_required(VERSION 3.22)
project(FoudreEcole VERSION 0.1.0)

# Foudre-Ecole : les lecons pour apprendre a fabriquer des plugins Foudre Audio.
# Chaque lecon est un petit plugin JUCE range dans lecons/NN-nom/.
# JUCE est telecharge une seule fois pour toutes les lecons.

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

# Le tronc commun de la gamme (regles : cran au zero, demarrage neutre...)
FetchContent_Declare(FoudreCore
    GIT_REPOSITORY https://github.com/anthonyangelierleplan-design/Foudre-core.git
    GIT_TAG main
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(FoudreCore)

# ---- Les lecons (une ligne par lecon, on en ajoute au fil du parcours)
add_subdirectory(lecons/01-gain)
