// Proyecto Semestral: Simulador de Acceso a Estacionamiento
// Programa principal (bloque de integracion, de todo el equipo).
//
// Compilar (desde la carpeta del proyecto):
//   g++ -Wall -Wextra -std=c++17 -Iinclude src/main.cpp -o estacionamiento
// Ejecutar en macOS:
//   ./estacionamiento
// Ejecutar en Windows:
//   .\estacionamiento.exe
//
// Lean PROYECTO.md antes de escribir codigo.

#include <iostream>

#include "utilerias.h"
#include "estacionamiento.h"
#include "catalogo.h"
#include "codigos_lote.h"
#include "entrada.h"
#include "salida.h"
#include "mapa.h"
#include "caracteristica.h"

bool catalogoEsValido(const Estacionamiento& est) {
    bool valido = true;

    for (int i = 0; i < NUM_TIPOS; i++) {
        if (est.tipos[i].nombre.empty() ||
            est.tipos[i].capacidad <= 0 ||
            est.tipos[i].capacidad > MAX_CAJONES) {
            valido = false;
        }
    }

    return valido;
}
const int OPCION_ENTRADA = 1;
const int OPCION_SALIDA = 2;
const int OPCION_MAPA = 3;
const int OPCION_SALIR = 4;

void mostrarMenu() {
    std::cout << "\n";
    std::cout << OPCION_ENTRADA << ". Registrar entrada\n";
    std::cout << OPCION_SALIDA << ". Registrar salida\n";
    std::cout << OPCION_MAPA << ". Mostrar mapa\n";
    std::cout << OPCION_SALIR << ". Salir\n";
}