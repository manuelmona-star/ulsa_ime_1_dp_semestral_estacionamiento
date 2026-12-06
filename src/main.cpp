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