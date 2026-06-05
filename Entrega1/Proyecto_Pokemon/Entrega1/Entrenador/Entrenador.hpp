#ifndef ENTRENADOR_HPP
#define ENTRENADOR_HPP

#include <string>
#include "Pokemon.hpp"
#include "Objeto.hpp"

struct Entrenador {
    std::string nombre;
    Pokemon** equipo;       // Arreglo dinámico de punteros a Pokémon
    int pokemon_actual;
    Objeto* mochila;        // Arreglo dinámico de objetos

    // Constructor y Destructor para manejar memoria dinámica
    Entrenador(std::string _nombre);
    ~Entrenador();
};

#endif