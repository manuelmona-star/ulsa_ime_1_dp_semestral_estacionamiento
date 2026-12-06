#pragma once

// =====================================================
// MODULO 5: MAPA DEL ESTACIONAMIENTO
// Responsable: [nombre y matricula]
//
// Que hace:
//   - Muestra la matriz de cajones: X para ocupado, . para libre y
//     - para un cajon que no existe en esa zona (su capacidad es menor
//     que MAX_CAJONES).
//   - Todas las filas muestran MAX_CAJONES columnas.
//   - Debe cumplir fielmente el formato de la seccion 2.6 de PROYECTO.md.
//
// Temas que demuestra: matriz, ciclos anidados.
// =====================================================

#include <iostream>
#include <iomanip>

#include "estacionamiento.h"

// ---------- Antes de programar, responde en tu receta ----------
//
// 1. Tu modulo solo lee el Estacionamiento. ¿Que tipo de paso le
//    corresponde: por valor, por referencia o por referencia constante?
//    ¿Por que no conviene pasarlo por valor?
// 2. ¿Que recorre el ciclo de afuera y que recorre el de adentro?
// 3. El encabezado (1 2 3) llega hasta MAX_CAJONES. ¿Que pasa con tu
//    mapa si el equipo 2 cambia esa constante?
// 4. Para cada cajon, ¿como decides si imprimes X, . o -? ¿En que orden
//    revisas las condiciones? Pista: un cajon cuya columna es mayor o
//    igual que la capacidad de su tipo no existe.
// 5. Si escribes la funcion en dos partes (encabezado y filas), ¿que
//    hace cada una?
//
// Nota de C++: setw(n) reserva n espacios para el siguiente dato.
// left y right siguen activos hasta que los cambies:
//
//     std::cout << std::left << std::setw(12) << "TIPO";
//     std::cout << std::right << std::setw(3) << 1;
//
// ---------- Escribe aqui tus funciones ----------
const int ANCHO_COLUMNA_TIPO = 12;   
const int ANCHO_COLUMNA_CAJON = 3;  

const char SIMBOLO_OCUPADO = 'X';
const char SIMBOLO_LIBRE = '.';
const char SIMBOLO_NO_EXISTE = '-';

inline char simboloCajon(const Estacionamiento& est, int fila, int columna) {
    if (columna >= est.tipos[fila].capacidad) {
        return SIMBOLO_NO_EXISTE;
    }
    if (est.cajones[fila][columna].ocupado) {
        return SIMBOLO_OCUPADO;
    }
    return SIMBOLO_LIBRE;
}


inline void mostrarEncabezadoMapa() {
    std::cout << "--- MAPA DEL ESTACIONAMIENTO ---\n";
    std::cout << std::left << std::setw(ANCHO_COLUMNA_TIPO) << "TIPO";

    for (int columna = 0; columna < MAX_CAJONES; columna++) {
        std::cout << std::right << std::setw(ANCHO_COLUMNA_CAJON)
                  << columna + 1;
    }
    std::cout << "\n";
}


inline void mostrarMapa(const Estacionamiento& est) {
    mostrarEncabezadoMapa();

    for (int fila = 0; fila < NUM_TIPOS; fila++) {
        std::cout << std::left << std::setw(ANCHO_COLUMNA_TIPO)
                  << est.tipos[fila].nombre;

        for (int columna = 0; columna < MAX_CAJONES; columna++) {
            std::cout << std::right << std::setw(ANCHO_COLUMNA_CAJON)
                      << simboloCajon(est, fila, columna);
        }
        std::cout << "\n";
    }

    std::cout << "\n";
    std::cout << SIMBOLO_OCUPADO << ": ocupado   "
              << SIMBOLO_LIBRE << ": libre   "
              << SIMBOLO_NO_EXISTE << ": no existe\n";
}