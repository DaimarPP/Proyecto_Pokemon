#ifndef POKEMON_HPP
#define POKEMON_HPP

#include <string>

// Orden exacto basado en la matriz de juego.cpp
enum class Tipo {
    NORMAL = 0,
    FUEGO = 1,
    AGUA = 2,
    PLANTA = 3,
    ELECTRICO = 4
};

struct Pokemon {
    std::string nombre;
    std::string especie;
    Tipo tipo;
    int vida_maxima;
    int vida_actual;
    int ataque;
    int defensa;
    int velocidad;
    int nivel;
};

#endif