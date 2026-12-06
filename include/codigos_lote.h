#pragma once

// =====================================================
// MODULO 4: CODIGOS DE LOTE
// Responsable: [nombre y matricula]
//
// Que hace:
//   - Arma el codigo de un lote a partir de su fila y su columna.
//     Ejemplo: fila 0 (SUV), columna 0 -> "SUV-01".
//   - Convierte un codigo tecleado por el usuario en su cajon.
//     Ejemplo: "suv-02" -> el cajon de la fila 0, columna 1.
//
// Temas que demuestra: manipulacion de cadenas, apuntadores, funciones.
// Estructura obligatoria: la conversion de un codigo devuelve un
// apuntador al Cajon, o nullptr si el codigo no es valido.
//
// IMPORTANTE: los modulos 2 y 3 usan tus funciones. Acuerda con ellos,
// desde el inicio, como se llaman, que reciben y que devuelven.
// =====================================================

#include <string>

#include "utilerias.h"
#include "estacionamiento.h"
#include "catalogo.h"

// ---------- Antes de programar, responde en tu receta ----------
//
// Para armar un codigo:
// 1. ¿Como conviertes un numero en texto? Revisa to_string.
// 2. La columna 0 es el cajon 01. ¿Que le sumas a la columna?
// 3. ¿Como agregas el 0 a la izquierda cuando el numero es menor que 10?
//
// Para convertir un codigo en su cajon:
// 4. ¿Que partes tiene un codigo? ¿Que caracter las separa?
//    Revisa find y substr de la clase string.
// 5. ¿Que codigos no son validos? Piensa en "SUV01", "SUV-", "-01",
//    "MOTO-01" (tipo inexistente), "SUV-00", "SUV-09" y "SUV-0A".
// 6. ¿Como sabes que la parte del numero solo tiene digitos antes de
//    convertirla? Revisa isdigit y stoi.
// 7. Con el tipo y el numero, ¿como llegas al cajon de la matriz?
//    Un lote existe solo si su numero esta entre 1 y la capacidad de su
//    tipo (seccion 2.1). ¿Por que no basta con revisar MAX_CAJONES?
// 8. ¿Por que devuelves un apuntador al cajon y no una copia?
//
// Ejemplo de find y substr:
//
//     std::string texto = "SUV-02";
//     std::size_t guion = texto.find('-');           // guion vale 3
//     std::string parte1 = texto.substr(0, guion);   // "SUV"
//     std::string parte2 = texto.substr(guion + 1);  // "02"
//     // Si no hay guion, find devuelve std::string::npos.
//
// ---------- Escribe aqui tus funciones ----------
// Genera el codigo de un lote usando su fila y columna.
inline std::string generarCodigoLote(
    const Estacionamiento& est,
    int fila,
    int columna
) {
   
    if (fila < 0 || fila >= NUM_TIPOS ||
        columna < 0 || columna >= MAX_CAJONES) {
        return "";
    }
    
    if (columna >= est.tipos[fila].capacidad) {
        return "";
    }
    
    std::string nombre = est.tipos[fila].nombre;
   
    std::string numero = std::to_string(columna + 1);
  while (static_cast<int>(numero.size()) < DIGITOS_LOTE) {
        numero = "0" + numero;
    }

    return aMayusculas(nombre) + "-" + numero;
}

inline Cajon* buscarCajonPorCodigo(
    Estacionamiento& est,
    const std::string& codigo
) {    
    std::string texto = aMayusculas(codigo);
   
    std::size_t guion = texto.find('-');
    
    if (guion == std::string::npos) {
        return nullptr;
    }
   
    std::string nombre = texto.substr(0, guion);
    std::string numeroTexto = texto.substr(guion + 1);
     if (nombre.empty() ||
        static_cast<int>(numeroTexto.size()) != DIGITOS_LOTE) { {
        return nullptr;
    }

  
    for (char c : numeroTexto) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return nullptr;
        }
    }

    int numero = std::stoi(numeroTexto);
   
    if (numero < 1) {
        return nullptr;
    }
    
    TipoVehiculo* tipo = buscarTipo(est, nombre);

    if (tipo == nullptr) {
        return nullptr;
    }
    
     int fila = obtenerFila(est, tipo);
    
    if (numero > tipo->capacidad || numero > MAX_CAJONES) {
        return nullptr;
    }
    
    int columna = numero - 1;

    return &est.cajones[fila][columna];
}