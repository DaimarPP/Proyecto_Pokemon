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