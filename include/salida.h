#pragma once

// =====================================================
// MODULO 3: REGISTRO DE SALIDA
// Responsable: [nombre y matricula]
//
// Que hace:
//   - Pide el codigo del lote.
//   - Obtiene el cajon de ese codigo (modulo 4).
//   - Rechaza codigos invalidos y lotes que estan libres.
//   - Libera el cajon y confirma la salida.
//
// Temas que demuestra: apuntadores, matriz.
// Estructura obligatoria: la salida libera el cajon a traves del
// apuntador que devuelve el modulo 4.
// =====================================================

#include <iostream>
#include <string>

#include "utilerias.h"
#include "estacionamiento.h"
#include "codigos_lote.h"

// ---------- Antes de programar, responde en tu receta ----------
//
// 1. ¿Que casos de rechazo hay? Piensa en un codigo mal escrito, un lote
//    que no existe y un lote que esta libre. ¿Cuales detecta el modulo 4
//    y cual detectas tu? Los dos primeros pueden compartir mensaje; el
//    lote libre tiene el suyo.
// 2. Si el modulo 4 te devuelve nullptr, ¿que significa?
// 3. ¿Que cambia en el cajon cuando el vehiculo sale? ¿Que datos conviene
//    conservar, aunque el cajon ya este libre?
// 4. ¿Por que no necesitas recorrer la matriz en este modulo?
//
// ---------- Conexion con la caracteristica unica ----------
//
// Algunas caracteristicas necesitan actuar justo despues de una salida
// (por ejemplo, calcular el tiempo o imprimir un ticket). Esa conexion
// se escribe en main.cpp, no en este archivo.
//
// PISTA: igual que en la entrada, ¿que conviene que devuelva tu funcion
//        principal para que main.cpp pueda conectarla?
// PISTA: si al liberar el cajon borras todos sus datos, ¿podra la
//        caracteristica unica saber cuando entro el vehiculo o de que
//        tipo era?
//
// ---------- Escribe aqui tus funciones ----------
// Libera un cajon a traves de su apuntador.
// Solo cambia "ocupado": el codigo del lote y la hora de entrada se
// conservan para que la caracteristica unica pueda usarlos despues.
//
// Recibe: apuntador al cajon que se va a liberar.
// Devuelve: nada.
inline void liberarCajon(Cajon* cajon) {
    cajon->ocupado = false;
}

inline void mostrarSalidaRegistrada(const Cajon* cajon) {
    std::cout << "Salida registrada.\n";
    std::cout << "Lote liberado: " << cajon->codigoLote << "\n";
}

inline Cajon* registrarSalida(Estacionamiento& est) {
    std::string codigo = leerCadena("Codigo del lote: ");

    Cajon* cajon = buscarCajonPorCodigo(est, codigo);
    if (cajon == nullptr) {
        std::cout << "Salida rechazada: el codigo " << aMayusculas(codigo)
                  << " no es valido o el lote no existe.\n";
        return nullptr;
    }

    if (!cajon->ocupado) {
        std::cout << "Salida rechazada: el lote " << aMayusculas(codigo)
                  << " esta libre.\n";
        return nullptr;
    }
  liberarCajon(cajon);
    mostrarSalidaRegistrada(cajon);

    return cajon;
}
