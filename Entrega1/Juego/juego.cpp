#include "Juego.hpp"
#include <iostream>

// Orden de tipos en la matriz: 0: NORMAL, 1: FUEGO, 2: AGUA, 3: PLANTA, 4: ELECTRICO
const float TABLA_EFECTIVIDAD[5][5] = {

    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.5f, 0.5f, 2.0f, 1.0f },
    { 1.0f, 2.0f, 0.5f, 0.5f, 1.0f },
    { 1.0f, 0.5f, 2.0f, 0.5f, 1.0f },
    { 1.0f, 1.0f, 2.0f, 0.5f, 0.5f }  
};

int Juego::calcular_daño(Pokemon* atacante, Pokemon* defensor) {
    
    int index_at = static_cast<int>(atacante->tipo);
    int index_def = static_cast<int>(defensor->tipo);
    
    float efectividad = TABLA_EFECTIVIDAD[index_at][index_def];
    
    // Fórmula de daño base
    int daño_base = atacante->ataque - (defensor->defensa / 2);
    
    if (daño_base <= 0) {
        daño_base = 1;
    }
    
    int daño_final = static_cast<int>(daño_base * efectividad);
    return daño_final;
}