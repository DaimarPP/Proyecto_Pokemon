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

void Juego::turno_cpu(Entrenador* cpu, Entrenador* jugador) {
    Pokemon* p_cpu = cpu->equipo[cpu->pokemon_actual];
    Pokemon* p_jugador = jugador->equipo[jugador->pokemon_actual];
    
    // La CPU revisa si su vida está baja (menos del 25%) y si tiene pociones disponibles
    // Asumimos que el objeto en el índice 0 de la mochila es la poción de vida (diseño del Integrante 1)
    if (p_cpu->vida_actual < (p_cpu->vida_maxima * 0.25) && cpu->mochila[0].cantidad > 0) {
        
        // Curar al Pokémon
        p_cpu->vida_actual += cpu->mochila[0].puntos_curacion;
        
        // No permitir que la vida pase del máximo estipulado
        if (p_cpu->vida_actual > p_cpu->vida_maxima) {
            p_cpu->vida_actual = p_cpu->vida_maxima;
        }
        
        // Restar la poción usada de la mochila
        cpu->mochila[0].cantidad--;
        
    } else {
        // Si no cumple las condiciones de curación, ataca al jugador
        int daño = calcular_daño(p_cpu, p_jugador);
        p_jugador->vida_actual -= daño;
        
        // Evitar que la vida quede en números negativos
        if (p_jugador->vida_actual < 0) {
            p_jugador->vida_actual = 0;
        }
    }
}

bool Juego::verificar_estado_combate(Entrenador* jugador, Entrenador* cpu) {

    if (jugador == nullptr || cpu == nullptr) {
        return false;
    }
    if (jugador->equipo == nullptr || cpu->equipo == nullptr) {
        return false;
    }
    
    if (jugador->pokemon_actual < 0 || jugador->pokemon_actual > 2 ||
        cpu->pokemon_actual < 0 || cpu->pokemon_actual > 2) {
        return false;
    }
    
    return true;
}

float Juego::obtener_multiplicador_y_mensaje(Pokemon* atacante, Pokemon* defensor) {
    int index_at = static_cast<int>(atacante->tipo);
    int index_def = static_cast<int>(defensor->tipo);
    
    float efectividad = TABLA_EFECTIVIDAD[index_at][index_def];
    
    return efectividad; 
}

bool Juego::procesar_cambio_forzado(Entrenador* entrenador) {
    if (entrenador->equipo[entrenador->pokemon_actual]->vida_actual > 0) {
        return true; 
    }
    
    for (int i = 0; i < 3; i++) {
        if (entrenador->equipo[i]->vida_actual > 0) {
            entrenador->pokemon_actual = i; 
            return true; 
        }
    }
    
    return false; 
}

void Juego::restablecer_simulador(Entrenador* jugador, Entrenador* cpu) {

    for (int i = 0; i < 3; i++) {
        if (jugador->equipo[i] != nullptr) {
            jugador->equipo[i]->vida_actual = jugador->equipo[i]->vida_maxima;
        }
        if (cpu->equipo[i] != nullptr) {
            cpu->equipo[i]->vida_actual = cpu->equipo[i]->vida_maxima;
        }
    }
    
    if (jugador->mochila != nullptr) jugador->mochila[0].cantidad = 3;
    if (cpu->mochila != nullptr) cpu->mochila[0].cantidad = 3;
}