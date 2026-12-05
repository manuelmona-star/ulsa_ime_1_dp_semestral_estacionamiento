#pragma once

// =====================================================
// MODULO 2: REGISTRO DE ENTRADA
// Responsable: [nombre y matricula]
//
// Que hace:
//   - Pide el tipo de vehiculo y lo valida con el catalogo (modulo 1).
//   - Busca el primer cajon libre de esa zona, de izquierda a derecha.
//   - Ocupa el cajon y muestra el codigo del lote (modulo 4).
//   - Rechaza tipos que no existen y zonas llenas.
//
// Temas que demuestra: matriz, apuntadores, paso por referencia.
// Estructura obligatoria: la busqueda del primer cajon libre devuelve un
// apuntador al Cajon, o nullptr si la zona esta llena. La entrada ocupa
// el cajon a traves de ese apuntador.
// =====================================================

#include <iostream>
#include <string>

#include "utilerias.h"
#include "estacionamiento.h"
#include "catalogo.h"
#include "codigos_lote.h"

// ---------- Antes de programar, responde en tu receta ----------
//
// 1. Con el tipo encontrado, ¿como sabes en que fila de la matriz buscar?
//    Revisa la nota de C++ de catalogo.h.
// 2. ¿Hasta que columna recorres la fila: hasta MAX_CAJONES o hasta la
//    capacidad de ese tipo? ¿Por que?
// 3. ¿Que devuelves si no hay cajon libre? ¿Quien muestra el mensaje de
//    rechazo?
// 4. Al ocupar un cajon a traves de un apuntador, ¿se modifica el cajon
//    de la matriz o una copia?
// 5. ¿Que otros datos del Cajon deberias guardar al ocuparlo?
//    Revisa las pistas de estacionamiento.h.
//
// ---------- Conexion con la caracteristica unica ----------
//
// La caracteristica unica de algunos equipos necesita actuar justo
// despues de una entrada (por ejemplo, guardar la hora). Esa conexion se
// escribe en main.cpp, no en este archivo.
//
// PISTA: para que main.cpp pueda conectarla, ¿que conviene que devuelva tu
//        funcion principal? Piensa en el cajon que acabas de ocupar, o en
//        nullptr si la entrada se rechazo.
//
// Ejemplo de como lo usaria main.cpp:
//
//     Cajon* cajon = /* tu funcion de entrada */;
//     if (cajon != nullptr) {
//         // aqui se conecta la caracteristica unica
//     }
//
// ---------- Escribe aqui tus funciones ----------

// Busca el primer cajon libre de una zona, de izquierda a derecha.
// Solo recorre hasta la capacidad del tipo: las columnas que sobran
// hasta MAX_CAJONES no existen en esa zona.
//
// Recibe: el estacionamiento (por referencia, porque devuelve un
//         apuntador a uno de sus cajones) y la fila del tipo (por valor).
// Devuelve: apuntador al primer cajon libre, o nullptr si la zona esta llena.
inline Cajon* buscarCajonLibre(Estacionamiento& est, int fila) {
    int capacidad = est.tipos[fila].capacidad;

    for (int columna = 0; columna < capacidad; columna++) {
        if (!est.cajones[fila][columna].ocupado) {
            return &est.cajones[fila][columna];
        }
    }

    return nullptr;
}

// Ocupa un cajon a traves de su apuntador y guarda su codigo de lote.
// Como recibe un apuntador, modifica el cajon de la matriz, no una copia.
//
// Recibe: apuntador al cajon y el codigo del lote (por referencia constante).
// Devuelve: nada.
inline void ocuparCajon(Cajon* cajon, const std::string& codigo) {
    cajon->ocupado = true;
    cajon->codigoLote = codigo;
}

// Muestra la confirmacion de la entrada con el formato de la seccion 2.6.
//
// Recibe: el tipo (apuntador constante, solo se lee) y el cajon ocupado.
// Devuelve: nada.
inline void mostrarEntradaRegistrada(const TipoVehiculo* tipo,
                                     const Cajon* cajon) {
    std::cout << "Entrada registrada.\n";
    std::cout << "Tipo: " << tipo->nombre << "\n";
    std::cout << "Codigo del lote: " << cajon->codigoLote << "\n";
}

// Registra la entrada de un vehiculo:
//   1. Pide el tipo y lo busca en el catalogo (modulo 1).
//   2. Busca el primer cajon libre de su zona.
//   3. Ocupa el cajon con el codigo que arma el modulo 4.
//
// Recibe: el estacionamiento por referencia, porque lo modifica.
// Devuelve: apuntador al cajon ocupado, o nullptr si la entrada se rechazo.
inline Cajon* registrarEntrada(Estacionamiento& est) {
    std::string nombre = leerCadena("Tipo de vehiculo: ");

    // Rechazo 1: el tipo no existe en el catalogo.
    TipoVehiculo* tipo = buscarTipo(est, nombre);
    if (tipo == nullptr) {
        std::cout << "Entrada rechazada: el tipo " << aMayusculas(nombre)
                  << " no existe.\n";
        mostrarTiposValidos(est);
        return nullptr;
    }

    // Rechazo 2: la zona de ese tipo esta llena.
    int fila = obtenerFila(est, tipo);
    Cajon* cajon = buscarCajonLibre(est, fila);
    if (cajon == nullptr) {
        std::cout << "Entrada rechazada: la zona " << tipo->nombre
                  << " esta llena.\n";
        return nullptr;
    }

    // La columna se obtiene restando el inicio de la fila al apuntador.
    int columna = static_cast<int>(cajon - est.cajones[fila]);

    ocuparCajon(cajon, generarCodigoLote(est, fila, columna));
    mostrarEntradaRegistrada(tipo, cajon);

    return cajon;
}
