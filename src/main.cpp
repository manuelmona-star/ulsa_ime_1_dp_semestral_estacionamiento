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

void avisarOpcionNoValida(int opcion) {
    std::cout << "Opcion no valida: " << opcion << ". Elige una opcion del "
              << OPCION_ENTRADA << " al " << OPCION_SALIR << ".\n";
}

void atenderSalida(Estacionamiento& est) {
    Cajon* cajon = registrarSalida(est);
    if (cajon != nullptr) {
        // CONEXION 2: despues de una salida aceptada (modulo 6).
        registrarHoraSalida(est, cajon);
    }
}
void terminarPrograma(const Estacionamiento& est) {
    mostrarResumenEstancias(est);
    std::cout << "Fin del programa.\n";
}

void atenderEntrada(Estacionamiento& est) {
    Cajon* cajon = registrarEntrada(est);
    if (cajon != nullptr) {
        // CONEXION 1: despues de una entrada aceptada (modulo 6).
        registrarHoraEntrada(cajon);
    }
}

int main() {
    // Todos los datos del programa viven en esta variable.
    Estacionamiento est;

    inicializarCatalogo(est);
    if (!catalogoEsValido(est)) {
        std::cout << "Error: el catalogo no es valido.\n";
        return 1;
    }

    int opcion = 0;

    // El menu se repite hasta elegir "Salir".
    do {
        mostrarMenu();
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case OPCION_ENTRADA:
                atenderEntrada(est);
                break;
            case OPCION_SALIDA:
                atenderSalida(est);
                break;
            case OPCION_MAPA:
                mostrarMapa(est);
                break;
            case OPCION_SALIR:
                terminarPrograma(est);
                break;
            default:
                avisarOpcionNoValida(opcion);
                break;
        }
    } while (opcion != OPCION_SALIR);

    return 0;
}
