#include "Entrenador.hpp"

Entrenador::Entrenador(std::string _nombre) {
    nombre = _nombre;
    equipo = new Pokemon*[3]; // Memoria dinámica para 3 punteros
    for(int i = 0; i < 3; i++) {
        equipo[i] = nullptr;
    }
    pokemon_actual = 0;
    mochila = new Objeto[1];  // Memoria dinámica para 1 tipo de objeto (Pociones)
}

Entrenador::~Entrenador() {
    // Liberar cada Pokémon individualmente
    for(int i = 0; i < 3; i++) {
        if (equipo[i] != nullptr) {
            delete equipo[i];
        }
    }
    // Liberar los arreglos
    delete[] equipo;
    delete[] mochila;
}