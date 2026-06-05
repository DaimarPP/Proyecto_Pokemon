#ifndef JUEGO_HPP
#define JUEGO_HPP

#include "../Entrenador/Pokemon.hpp"
#include "../Entrenador/Entrenador.hpp"

class Juego {
public:
    // Calcula el daño de un ataque considerando tipos
    int calcular_daño(Pokemon* atacante, Pokemon* defensor);

    // Turno automático de la CPU
    void turno_cpu(Entrenador* cpu, Entrenador* jugador);

    // Verifica que el combate esté en un estado válido
    bool verificar_estado_combate(Entrenador* jugador, Entrenador* cpu);

    // Obtiene el multiplicador de efectividad según los tipos
    float obtener_multiplicador_y_mensaje(Pokemon* atacante, Pokemon* defensor);

    // Cambia automáticamente a otro Pokémon si el actual fue derrotado
    bool procesar_cambio_forzado(Entrenador* entrenador);

    // Reinicia vidas y objetos para comenzar una nueva batalla
    void restablecer_simulador(Entrenador* jugador, Entrenador* cpu);
};

#endif
