#include <iostream>
#include "Juego/Juego.hpp"
#include "Entrenador/Pokemon.hpp"
#include "Entrenador/Entrenador.hpp"

using namespace std;

// Función para imprimir los tipos como texto
string tipoToString(Tipo t) {
    switch(t) {
        case Tipo::NORMAL: return "Normal";
        case Tipo::FUEGO: return "Fuego";
        case Tipo::AGUA: return "Agua";
        case Tipo::PLANTA: return "Planta";
        case Tipo::ELECTRICO: return "Electrico";
        default: return "Desconocido";
    }
}

// Función para mostrar los equipos en el menú
void ver_equipos(Entrenador* jugador, Entrenador* cpu) {
    cout << "\n--- EQUIPO DE " << jugador->nombre << " ---" << endl;
    for (int i = 0; i < 3; i++) {
        Pokemon* p = jugador->equipo[i];
        cout << i+1 << ". " << p->nombre << " (" << tipoToString(p->tipo) 
             << ") - HP: " << p->vida_actual << "/" << p->vida_maxima << endl;
    }

    cout << "\n--- EQUIPO DE " << cpu->nombre << " ---" << endl;
    for (int i = 0; i < 3; i++) {
        Pokemon* p = cpu->equipo[i];
        cout << i+1 << ". " << p->nombre << " (" << tipoToString(p->tipo) 
             << ") - HP: " << p->vida_actual << "/" << p->vida_maxima << endl;
    }
    cout << endl;
}

int main() {
    // 1. Inicialización de Memoria Dinámica e instancias
    Entrenador* jugador = new Entrenador("Jugador");
    Entrenador* cpu = new Entrenador("Rival CPU");
    Juego juego;

    // Hardcodeo de Pokémon Jugador
    jugador->equipo[0] = new Pokemon{"Pikachu", "Raton", Tipo::ELECTRICO, 100, 100, 55, 40, 90, 5};
    jugador->equipo[1] = new Pokemon{"Bulbasaur", "Semilla", Tipo::PLANTA, 110, 110, 49, 49, 45, 5};
    jugador->equipo[2] = new Pokemon{"Charmander", "Lagartija", Tipo::FUEGO, 95, 95, 52, 43, 65, 5};
    jugador->mochila[0] = {"Pocion", 3, 50};

    // Hardcodeo de Pokémon CPU
    cpu->equipo[0] = new Pokemon{"Squirtle", "Tortuga", Tipo::AGUA, 110, 110, 48, 65, 43, 5};
    cpu->equipo[1] = new Pokemon{"Pidgey", "Pajaro", Tipo::NORMAL, 90, 90, 45, 40, 56, 5};
    cpu->equipo[2] = new Pokemon{"Vulpix", "Zorro", Tipo::FUEGO, 95, 95, 41, 40, 65, 5};
    cpu->mochila[0] = {"Pocion", 3, 50};

    int opcion_menu = 0;

    // 2. Bucle del Menú Principal
    while (opcion_menu != 3) {
        cout << "=== SIMULADOR DE BATALLA POKEMON ===" << endl;
        cout << "1. Ver equipos" << endl;
        cout << "2. Iniciar batalla" << endl;
        cout << "3. Salir" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion_menu;

        if (opcion_menu == 1) {
            ver_equipos(jugador, cpu);
        } 
        else if (opcion_menu == 2) {
            juego.restablecer_simulador(jugador, cpu);
            bool en_batalla = true;
            cout << "\n¡Comienza la batalla!\n" << endl;

            while (en_batalla && juego.verificar_estado_combate(jugador, cpu)) {
                Pokemon* p_jugador = jugador->equipo[jugador->pokemon_actual];
                Pokemon* p_cpu = cpu->equipo[cpu->pokemon_actual];

                cout << "\n=== NUEVO TURNO ===" << endl;
                cout << "Tu " << p_jugador->nombre << " (HP: " << p_jugador->vida_actual << ")" << endl;
                cout << "Rival " << p_cpu->nombre << " (HP: " << p_cpu->vida_actual << ")" << endl;
                
                int accion;
                cout << "Acciones: 1. Atacar | 2. Usar Objeto (" << jugador->mochila[0].cantidad << " restantes) | 3. Cambiar Pokemon\nOpcion: ";
                cin >> accion;

                bool turno_valido = false;

                if (accion == 1) { // Atacar
                    int danio = juego.calcular_dano(p_jugador, p_cpu);
                    float efect = juego.obtener_multiplicador_y_mensaje(p_jugador, p_cpu);
                    p_cpu->vida_actual -= danio;
                    cout << p_jugador->nombre << " ataca y causa " << danio << " de danio." << endl;
                    if (efect > 1.0f) cout << "¡Es muy eficaz!" << endl;
                    else if (efect < 1.0f) cout << "No es muy eficaz..." << endl;
                    turno_valido = true;
                } 
                else if (accion == 2) { // Usar Objeto
                    if (jugador->mochila[0].cantidad > 0) {
                        p_jugador->vida_actual += jugador->mochila[0].puntos_curacion;
                        if (p_jugador->vida_actual > p_jugador->vida_maxima) p_jugador->vida_actual = p_jugador->vida_maxima;
                        jugador->mochila[0].cantidad--;
                        cout << "Usaste " << jugador->mochila[0].nombre << ". HP restaurado." << endl;
                        turno_valido = true;
                    } else {
                        cout << "¡No te quedan pociones!" << endl;
                    }
                }
                else if (accion == 3) { // Cambiar Pokemon
                    cout << "Elige un Pokemon:" << endl;
                    for (int i = 0; i < 3; i++) {
                        if (jugador->equipo[i]->vida_actual > 0)
                            cout << i+1 << ". " << jugador->equipo[i]->nombre << " (HP: " << jugador->equipo[i]->vida_actual << ")" << endl;
                    }
                    int eleccion;
                    cin >> eleccion;
                    eleccion--; // Ajuste de índice
                    if (eleccion >= 0 && eleccion < 3 && jugador->equipo[eleccion]->vida_actual > 0) {
                        jugador->pokemon_actual = eleccion;
                        cout << "¡Adelante " << jugador->equipo[eleccion]->nombre << "!" << endl;
                        turno_valido = true;
                    } else {
                        cout << "Seleccion invalida o Pokemon debilitado." << endl;
                    }
                }

                if (!turno_valido) continue;

                // Verificar si la CPU fue derrotada en este turno
                if (p_cpu->vida_actual <= 0) {
                    cout << p_cpu->nombre << " enemigo se ha debilitado." << endl;
                    if (!juego.procesar_cambio_forzado(cpu)) {
                        cout << "\n¡FELICIDADES! Has ganado la batalla." << endl;
                        en_batalla = false;
                        break;
                    } else {
                        cout << "La CPU cambia a " << cpu->equipo[cpu->pokemon_actual]->nombre << endl;
                    }
                }

                // Turno de la CPU
                if (en_batalla) {
                    cout << "\n--- Turno CPU ---" << endl;
                    juego.turno_cpu(cpu, jugador);

                    if (jugador->equipo[jugador->pokemon_actual]->vida_actual <= 0) {
                        cout << "¡Tu " << jugador->equipo[jugador->pokemon_actual]->nombre << " se ha debilitado!" << endl;
                        if (!juego.procesar_cambio_forzado(jugador)) {
                            cout << "\nTe has quedado sin Pokemon. HAS PERDIDO." << endl;
                            en_batalla = false;
                        } else {
                            cout << "Te ves obligado a sacar a " << jugador->equipo[jugador->pokemon_actual]->nombre << endl;
                        }
                    }
                }
            }
        }
    }

    // 3. Limpieza estricta de memoria dinámica
    cout << "Liberando memoria y saliendo..." << endl;
    delete jugador;
    delete cpu;

    return 0;
}